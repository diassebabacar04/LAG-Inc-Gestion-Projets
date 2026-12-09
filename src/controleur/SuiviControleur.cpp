#include "SuiviControleur.h"

#include <algorithm>
#include <QFile>
#include <QMap>
#include "ProjetControleur.h"
#include "Session.h"
#include "TacheControleur.h"
#include "../dao/TacheDao.h"
#include "../dao/TempsDao.h"

namespace {

// Heures saisies sur la tâche et toutes ses sous-tâches.
double reelles(int id, const QMap<int, QList<int>>& enfants, const QMap<int, double>& saisies)
{
    double somme = saisies.value(id);
    for (int fils : enfants.value(id)) somme += reelles(fils, enfants, saisies);
    return somme;
}

QString nombre(double x)
{
    return QString::number(x, 'f', 1).replace('.', ',');
}

} // namespace

LigneSuivi::Alerte SuiviControleur::alerte(double estimees, double reelles)
{
    if (reelles > estimees) return LigneSuivi::Alerte::Rouge;
    if (estimees > 0 && reelles > 0.8 * estimees) return LigneSuivi::Alerte::Orange;
    return LigneSuivi::Alerte::Aucune;
}

QList<LigneSuivi> SuiviControleur::tableau()
{
    const Session& s = Session::instance();
    if (!s.estConnecte() || s.utilisateur().role == Role::Employe) return {};
    const bool admin = s.utilisateur().role == Role::Administrateur;

    const QMap<int, double> saisies = TempsDao().heuresParTache();
    QList<LigneSuivi> lignes;
    for (const Projet& p : ProjetControleur().lister()) {
        if (!admin && p.idGestionnaire != s.utilisateur().id) continue;

        const QList<Tache> taches = TacheDao().listerParProjet(p.id);
        const QMap<int, QString> numeros = TacheControleur::numeros(taches);
        const QMap<int, double> estimees = TacheControleur::totaux(taches);
        QMap<int, QList<int>> enfants;
        for (const Tache& t : taches) enfants[t.idParent].append(t.id);

        LigneSuivi projet;
        projet.estProjet = true;
        projet.codeProjet = p.code;
        projet.nom = p.nom;
        projet.estimees = p.heuresPrevues;
        projet.reelles = reelles(0, enfants, saisies);   // 0 = racine : toutes les tâches du projet
        projet.alerte = alerte(projet.estimees, projet.reelles);
        lignes.append(projet);

        for (const Tache& t : taches) {
            LigneSuivi l;
            l.niveau = numeros.value(t.id).count('.') + 1;
            l.codeProjet = p.code;
            l.nom = numeros.value(t.id) + " " + t.titre;
            l.estimees = estimees.value(t.id);
            l.reelles = reelles(t.id, enfants, saisies);
            l.alerte = alerte(l.estimees, l.reelles);
            lignes.append(l);
        }
    }
    // Les tâches dans l'ordre de l'arbre (1, 1.1, 1.2, 2, ...) sous chaque projet.
    std::stable_sort(lignes.begin(), lignes.end(), [](const LigneSuivi& a, const LigneSuivi& b) {
        if (a.codeProjet != b.codeProjet) return a.codeProjet < b.codeProjet;
        if (a.estProjet != b.estProjet) return a.estProjet;
        const QStringList na = a.nom.section(' ', 0, 0).split('.');
        const QStringList nb = b.nom.section(' ', 0, 0).split('.');
        for (int i = 0; i < qMin(na.size(), nb.size()); ++i) {
            if (na[i].toInt() != nb[i].toInt()) return na[i].toInt() < nb[i].toInt();
        }
        return na.size() < nb.size();
    });
    return lignes;
}

QString SuiviControleur::versCsv(const QList<LigneSuivi>& lignes)
{
    QString csv = "Projet;Tâche;Heures estimées;Heures réelles;Écart;% consommé\n";
    for (const LigneSuivi& l : lignes) {
        QString nom = l.nom;
        nom.replace(';', ',');
        csv += l.codeProjet + ";" + (l.estProjet ? QString("(projet) ") + nom : nom) + ";"
             + nombre(l.estimees) + ";" + nombre(l.reelles) + ";" + nombre(l.ecart()) + ";"
             + QString::number(l.pourcentage()) + "\n";
    }
    return csv;
}

bool SuiviControleur::exporterCsv(const QString& chemin, const QString& codeProjet)
{
    QList<LigneSuivi> lignes;
    for (const LigneSuivi& l : tableau()) {
        if (codeProjet.isEmpty() || l.codeProjet == codeProjet) lignes.append(l);
    }
    if (lignes.isEmpty()) return false;
    QFile f(chemin);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    f.write("\xEF\xBB\xBF");   // BOM : Excel lit bien les accents
    f.write(versCsv(lignes).toUtf8());
    return true;
}
