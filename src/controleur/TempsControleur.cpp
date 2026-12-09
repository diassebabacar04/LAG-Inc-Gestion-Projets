#include "TempsControleur.h"

#include "Session.h"
#include "../dao/TacheDao.h"
#include "../dao/TempsDao.h"

bool TempsControleur::estEmploye()
{
    const Session& s = Session::instance();
    return s.estConnecte() && s.utilisateur().role == Role::Employe;
}

QDate TempsControleur::lundi(const QDate& jour)
{
    return jour.addDays(1 - jour.dayOfWeek());
}

FeuilleTemps TempsControleur::feuille(const QDate& jour)
{
    FeuilleTemps f;
    f.debutSemaine = lundi(jour);
    if (!estEmploye()) return f;
    const Utilisateur& moi = Session::instance().utilisateur();
    f.idEmploye = moi.id;
    f.nomEmploye = moi.nomAffiche();
    if (const auto existante = TempsDao().trouver(moi.id, f.debutSemaine)) return *existante;
    return f;
}

bool TempsControleur::estModifiable(const FeuilleTemps& feuille)
{
    return feuille.statut == "Brouillon" || feuille.statut == "Rejetee";
}

QList<LigneFeuille> TempsControleur::lignesDesSaisies(const FeuilleTemps& feuille)
{
    QList<LigneFeuille> lignes;
    if (feuille.id == 0) return lignes;
    TacheDao tacheDao;
    for (const Saisie& s : TempsDao().saisies(feuille.id)) {   // triées par tâche
        if (lignes.isEmpty() || lignes.last().tache.id != s.idTache) {
            LigneFeuille l;
            l.tache = tacheDao.trouver(s.idTache).value_or(Tache());
            lignes.append(l);
        }
        lignes.last().heures.insert(s.date, s.heures);
        lignes.last().commentaires.insert(s.date, s.commentaire);
    }
    return lignes;
}

QList<LigneFeuille> TempsControleur::lignes(const FeuilleTemps& feuille)
{
    if (!estEmploye()) return {};
    const bool ouverte = estModifiable(feuille);
    QList<LigneFeuille> lignes = lignesDesSaisies(feuille);

    // Les tâches déjà saisies : modifiables seulement si on peut encore saisir dessus.
    const QList<Tache> saisissables = tachesSaisissables();
    QList<int> idsSaisissables;
    for (const Tache& t : saisissables) idsSaisissables.append(t.id);
    QList<int> dejaLa;
    for (LigneFeuille& l : lignes) {
        l.modifiable = ouverte && idsSaisissables.contains(l.tache.id);
        dejaLa.append(l.tache.id);
    }

    // Les autres tâches où l'on peut saisir, avec une ligne vide.
    for (const Tache& t : saisissables) {
        if (dejaLa.contains(t.id)) continue;
        LigneFeuille l;
        l.tache = t;
        l.modifiable = ouverte;
        lignes.append(l);
    }
    return lignes;
}

QList<Tache> TempsControleur::tachesSaisissables()
{
    if (!estEmploye()) return {};
    QList<Tache> resultat;
    for (const Tache& t : TacheDao().listerPourEmploye(Session::instance().utilisateur().id)) {
        if (t.statut != StatutTache::Terminee) resultat.append(t);
    }
    return resultat;
}

ResultatTemps TempsControleur::saisir(const QDate& date, int idTache, double heures, const QString& commentaire)
{
    if (!estEmploye()) return ResultatTemps::NonAutorise;
    if (date > QDate::currentDate()) return ResultatTemps::DateFuture;
    if (heures < 0 || heures > 24) return ResultatTemps::HeuresInvalides;
    if (commentaire.size() > COMMENTAIRE_MAX) return ResultatTemps::CommentaireTropLong;

    bool permise = false;   // tâche assignée à moi et pas terminée (US-16 crit 3, US-21)
    for (const Tache& t : tachesSaisissables()) permise = permise || t.id == idTache;
    if (!permise) return ResultatTemps::TacheFermee;

    FeuilleTemps f = feuille(date);
    if (!estModifiable(f)) return ResultatTemps::FeuilleVerrouillee;

    TempsDao dao;
    if (f.id == 0) {
        if (heures == 0) return ResultatTemps::Succes;   // rien à effacer
        f.id = dao.creerFeuille(f.idEmploye, f.debutSemaine);
        if (f.id == 0) return ResultatTemps::ErreurBD;
    }
    const bool ok = heures == 0 ? dao.effacer(f.id, idTache, date)
                                : dao.enregistrer(f.id, idTache, date, heures, commentaire.trimmed());
    return ok ? ResultatTemps::Succes : ResultatTemps::ErreurBD;
}

ResultatTemps TempsControleur::soumettre(const QDate& jour)
{
    if (!estEmploye()) return ResultatTemps::NonAutorise;
    const FeuilleTemps f = feuille(jour);
    if (!estModifiable(f)) return ResultatTemps::FeuilleVerrouillee;
    if (f.id == 0 || f.total <= 0) return ResultatTemps::FeuilleVide;
    return TempsDao().changerStatut(f.id, "Soumise") ? ResultatTemps::Succes : ResultatTemps::ErreurBD;
}

QMap<QDate, double> TempsControleur::totauxParJour(const QList<LigneFeuille>& lignes)
{
    QMap<QDate, double> totaux;
    for (const LigneFeuille& l : lignes) {
        for (auto it = l.heures.cbegin(); it != l.heures.cend(); ++it) totaux[it.key()] += it.value();
    }
    return totaux;
}

QList<QDate> TempsControleur::joursSansHeure(const QDate& lundi, const QList<LigneFeuille>& lignes,
                                             const QDate& aujourdhui)
{
    const QMap<QDate, double> totaux = totauxParJour(lignes);
    QList<QDate> vides;
    for (int i = 0; i < 5; ++i) {   // du lundi au vendredi, jusqu'à aujourd'hui
        const QDate jour = lundi.addDays(i);
        if (jour <= aujourdhui && totaux.value(jour) <= 0) vides.append(jour);
    }
    return vides;
}

QMap<int, double> TempsControleur::heuresPassees()
{
    if (!estEmploye()) return {};
    return TempsDao().heuresParTache();
}

double TempsControleur::totalSemaine(const QDate& jour)
{
    if (!estEmploye()) return 0;
    const QDate debut = lundi(jour);
    return TempsDao().heuresEmploye(Session::instance().utilisateur().id, debut, debut.addDays(6));
}

double TempsControleur::totalMois(const QDate& jour)
{
    double total = 0;
    for (double h : repartitionMois(jour)) total += h;
    return total;
}

QMap<QString, double> TempsControleur::repartitionMois(const QDate& jour)
{
    if (!estEmploye()) return {};
    const QDate debut(jour.year(), jour.month(), 1);
    return TempsDao().heuresParProjet(Session::instance().utilisateur().id, debut, debut.addMonths(1).addDays(-1));
}

QString TempsControleur::message(ResultatTemps resultat)
{
    switch (resultat) {
    case ResultatTemps::Succes:              return "";
    case ResultatTemps::NonAutorise:         return "Seul un employé saisit des heures.";
    case ResultatTemps::FeuilleVerrouillee:  return "Cette feuille est soumise ou approuvée : elle ne peut plus être modifiée.";
    case ResultatTemps::TacheFermee:         return "Cette tâche est terminée ou ne vous est plus assignée : aucune heure ne peut y être saisie.";
    case ResultatTemps::DateFuture:          return "Impossible de saisir des heures pour une date future.";
    case ResultatTemps::HeuresInvalides:     return "Les heures d'une journée doivent être entre 0 et 24.";
    case ResultatTemps::CommentaireTropLong: return "Le commentaire est limité à 200 caractères.";
    case ResultatTemps::FeuilleVide:         return "La feuille ne contient aucune heure.";
    case ResultatTemps::ErreurBD:            return "Impossible de joindre la base de données.";
    }
    return "";
}
