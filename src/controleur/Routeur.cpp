#include "Routeur.h"

#include "Session.h"

Ecran Routeur::ecranAccueil(Role role)
{
    switch (role) {
    case Role::Administrateur: return Ecran::Utilisateurs;
    case Role::Gestionnaire:   return Ecran::Projets;
    case Role::Employe:        return Ecran::MesTaches;   // sprint 5 : ses tâches et ses totaux (US-29)
    }
    return Ecran::Connexion;
}

// Table des droits du plan commun du sprint 3.
bool Routeur::peutAcceder(Role role, Ecran ecran)
{
    if (ecran == Ecran::Connexion) return true;

    switch (role) {
    case Role::Administrateur:
        return ecran == Ecran::Utilisateurs
            || ecran == Ecran::Projets
            || ecran == Ecran::DetailProjet
            || ecran == Ecran::Kanban
            || ecran == Ecran::TableauBord;

    case Role::Gestionnaire:
        // Feuille de temps pour le gestionnaire : question posée au PO.
        return ecran == Ecran::Projets
            || ecran == Ecran::DetailProjet
            || ecran == Ecran::Kanban
            || ecran == Ecran::Modeles
            || ecran == Ecran::Approbations
            || ecran == Ecran::TableauBord;

    case Role::Employe:
        // Sprint 4 : l'employé ouvre les projets où il a une tâche et déplace ses cartes.
        return ecran == Ecran::Projets
            || ecran == Ecran::DetailProjet
            || ecran == Ecran::Kanban
            || ecran == Ecran::MesTaches
            || ecran == Ecran::FeuilleTemps;
    }
    return false;
}

bool Routeur::peutAccederMaintenant(Ecran ecran)
{
    const Session& session = Session::instance();
    if (!session.estConnecte()) return ecran == Ecran::Connexion;
    return peutAcceder(session.utilisateur().role, ecran);
}

QList<Ecran> Routeur::menu(Role role)
{
    // Ordre du menu des mockups : Projets, Feuille de temps, Approbations, Tableau de bord, Utilisateurs.
    const QList<Ecran> ordre = {
        Ecran::Projets, Ecran::Modeles, Ecran::MesTaches, Ecran::FeuilleTemps,
        Ecran::Approbations, Ecran::TableauBord, Ecran::Utilisateurs
    };

    QList<Ecran> boutons;
    for (Ecran ecran : ordre) {
        if (peutAcceder(role, ecran)) boutons.append(ecran);
    }
    return boutons;
}

QString Routeur::titre(Ecran ecran)
{
    switch (ecran) {
    case Ecran::Connexion:    return "Connexion";
    case Ecran::Projets:      return "Projets";
    case Ecran::DetailProjet: return "Détail du projet";
    case Ecran::Kanban:       return "Kanban";
    case Ecran::MesTaches:    return "Mes tâches";
    case Ecran::FeuilleTemps: return "Feuille de temps";
    case Ecran::Approbations: return "Approbations";
    case Ecran::TableauBord:  return "Tableau de bord";
    case Ecran::Modeles:      return "Modèles";
    case Ecran::Utilisateurs: return "Utilisateurs";
    }
    return "";
}

QString Routeur::titreFenetre(Ecran ecran)
{
    return "LAG Inc. — " + titre(ecran);
}
