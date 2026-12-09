#include "TacheControleur.h"

#include <algorithm>

#include "ProjetControleur.h"
#include "Session.h"
#include "../dao/TacheDao.h"
#include "../dao/UtilisateurDao.h"

namespace {

void numeroter(const QMap<int, QList<int>>& enfants, int parent, const QString& prefixe,
               QMap<int, QString>& resultat)
{
    int rang = 1;
    for (int id : enfants.value(parent)) {
        const QString numero = prefixe.isEmpty() ? QString::number(rang) : prefixe + "." + QString::number(rang);
        resultat.insert(id, numero);
        numeroter(enfants, id, numero, resultat);
        ++rang;
    }
}

}

QList<Tache> TacheControleur::lister(int idProjet)
{
    if (!ProjetControleur().ouvrir(idProjet)) return {};
    return TacheDao().listerParProjet(idProjet);
}

ResultatTache TacheControleur::creer(Tache& tache)
{
    const auto projet = ProjetControleur().ouvrir(tache.idProjet);
    if (!projet || !ProjetControleur::estResponsable(*projet)) return ResultatTache::NonAutorise;

    tache.titre = tache.titre.trimmed();
    if (tache.titre.isEmpty())      return ResultatTache::TitreManquant;
    if (tache.heuresEstimees < 0)   return ResultatTache::HeuresInvalides;

    TacheDao dao;
    if (tache.idParent > 0) {
        const auto parent = dao.trouver(tache.idParent);
        if (!parent || parent->idProjet != tache.idProjet) return ResultatTache::ParentInvalide;
    }

    tache.statut = StatutTache::AFaire;
    tache.id = dao.creer(tache);
    return tache.id > 0 ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

ResultatTache TacheControleur::assigner(int idTache, int idEmploye)
{
    TacheDao dao;
    const auto tache = dao.trouver(idTache);
    if (!tache) return ResultatTache::ErreurBD;

    const auto projet = ProjetControleur().ouvrir(tache->idProjet);
    if (!projet || !ProjetControleur::estResponsable(*projet)) return ResultatTache::NonAutorise;

    bool employeActif = false;
    for (const Utilisateur& e : UtilisateurDao().listerEmployesActifs()) {
        if (e.id == idEmploye) employeActif = true;
    }
    if (!employeActif) return ResultatTache::EmployeInvalide;

    return dao.assigner(idTache, idEmploye) ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

ResultatTache TacheControleur::changerStatut(int idTache, StatutTache vers)
{
    TacheDao dao;
    const auto tache = dao.trouver(idTache);
    if (!tache) return ResultatTache::ErreurBD;
    if (tache->statut == vers) return ResultatTache::Succes;

    const Session& s = Session::instance();
    const auto projet = ProjetControleur().ouvrir(tache->idProjet);
    if (!s.estConnecte() || !projet || !peutDeplacer(s.utilisateur(), *projet, *tache, vers)) {
        return ResultatTache::NonAutorise;
    }
    return dao.changerStatut(idTache, vers) ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

bool TacheControleur::peutDeplacer(const Utilisateur& u, const Projet& p, const Tache& t, StatutTache vers)
{
    if (u.role == Role::Administrateur) return true;
    if (u.role == Role::Gestionnaire) return u.id == p.idGestionnaire;
    if (u.role == Role::Employe) {
        return t.idAssigne != 0
            && t.idAssigne == u.id
            && vers != StatutTache::Terminee
            && t.statut != StatutTache::Terminee;
    }
    return false;
}

QMap<int, QString> TacheControleur::numeros(const QList<Tache>& taches)
{
    QMap<int, QList<int>> enfants;   // id parent (0 = racine) -> ids des enfants, dans l'ordre des id
    QList<Tache> triees = taches;
    std::sort(triees.begin(), triees.end(), [](const Tache& a, const Tache& b) { return a.id < b.id; });
    for (const Tache& t : triees) enfants[t.idParent].append(t.id);

    QMap<int, QString> resultat;
    numeroter(enfants, 0, "", resultat);
    return resultat;
}

QString TacheControleur::message(ResultatTache resultat)
{
    switch (resultat) {
    case ResultatTache::Succes:          return "";
    case ResultatTache::NonAutorise:     return "Vous n'avez pas le droit de modifier cette tâche.";
    case ResultatTache::TitreManquant:   return "Le nom de la tâche est obligatoire.";
    case ResultatTache::HeuresInvalides: return "L'estimation ne peut pas être négative.";
    case ResultatTache::ParentInvalide:  return "La tâche parente n'appartient pas à ce projet.";
    case ResultatTache::EmployeInvalide: return "Choisissez un employé actif.";
    case ResultatTache::ErreurBD:        return "Impossible de joindre la base de données.";
    }
    return "";
}

QString TacheControleur::messageDeplacement(StatutTache vers, ResultatTache resultat)
{
    if (resultat == ResultatTache::NonAutorise && vers == StatutTache::Terminee) {
        return "Seul le gestionnaire du projet peut mettre une tâche dans « Terminée ».";
    }
    if (resultat == ResultatTache::NonAutorise) {
        return "Vous pouvez déplacer seulement les tâches qui vous sont assignées.";
    }
    return message(resultat);
}

namespace {

// Gestionnaire responsable du projet de la tâche ?
bool responsableDe(const Tache& t)
{
    const auto projet = ProjetControleur().ouvrir(t.idProjet);
    return projet && ProjetControleur::estResponsable(*projet);
}

double total(int id, const QMap<int, QList<const Tache*>>& enfants, const QMap<int, const Tache*>& parId,
             QMap<int, double>& resultat)
{
    const QList<const Tache*> fils = enfants.value(id);
    double somme = 0;
    if (fils.isEmpty()) somme = parId.value(id)->heuresEstimees;
    for (const Tache* f : fils) somme += total(f->id, enfants, parId, resultat);
    resultat.insert(id, somme);
    return somme;
}

}

ResultatTache TacheControleur::modifier(int idTache, const QString& titre, const QString& description, double heures)
{
    TacheDao dao;
    const auto tache = dao.trouver(idTache);
    if (!tache) return ResultatTache::ErreurBD;
    if (!responsableDe(*tache)) return ResultatTache::NonAutorise;
    if (titre.trimmed().isEmpty()) return ResultatTache::TitreManquant;
    if (heures < 0) return ResultatTache::HeuresInvalides;
    return dao.modifier(idTache, titre.trimmed(), description, heures) ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

ResultatTache TacheControleur::supprimer(int idTache)
{
    TacheDao dao;
    const auto tache = dao.trouver(idTache);
    if (!tache) return ResultatTache::ErreurBD;
    if (!responsableDe(*tache)) return ResultatTache::NonAutorise;
    return dao.supprimer(idTache) ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

ResultatTache TacheControleur::retirerAssignation(int idTache)
{
    TacheDao dao;
    const auto tache = dao.trouver(idTache);
    if (!tache) return ResultatTache::ErreurBD;
    if (!responsableDe(*tache)) return ResultatTache::NonAutorise;
    return dao.retirerAssignation(idTache) ? ResultatTache::Succes : ResultatTache::ErreurBD;
}

QList<Utilisateur> TacheControleur::employesAssignables(int idTache)
{
    const auto tache = TacheDao().trouver(idTache);
    QList<Utilisateur> liste;
    for (const Utilisateur& e : UtilisateurDao().listerEmployesActifs()) {
        if (!tache || e.id != tache->idAssigne) liste.append(e);
    }
    return liste;
}

QList<Tache> TacheControleur::mesTaches()
{
    const Session& s = Session::instance();
    if (!s.estConnecte() || s.utilisateur().role != Role::Employe) return {};
    return TacheDao().listerPourEmploye(s.utilisateur().id);
}

QMap<int, double> TacheControleur::totaux(const QList<Tache>& taches)
{
    QMap<int, QList<const Tache*>> enfants;
    QMap<int, const Tache*> parId;
    for (const Tache& t : taches) parId.insert(t.id, &t);
    for (const Tache& t : taches) {
        if (t.idParent != 0 && parId.contains(t.idParent)) enfants[t.idParent].append(&t);
    }
    QMap<int, double> resultat;
    for (const Tache& t : taches) {
        if (t.idParent == 0 || !parId.contains(t.idParent)) total(t.id, enfants, parId, resultat);
    }
    return resultat;
}

int TacheControleur::pourcentageTerminees(const QList<Tache>& taches)
{
    if (taches.isEmpty()) return 0;
    int terminees = 0;
    for (const Tache& t : taches) if (t.statut == StatutTache::Terminee) ++terminees;
    return qRound(100.0 * terminees / taches.size());
}
