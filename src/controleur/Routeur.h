#pragma once

#include <QList>
#include <QString>
#include "../modele/Role.h"

// Les écrans de l'application, un par mockup du sprint 1.
enum class Ecran {
    Connexion,      // Figure 1
    Projets,        // Figure 2
    DetailProjet,   // Figure 3
    Kanban,         // Figure 4
    MesTaches,      // onglet "Mes tâches" de la figure 5
    FeuilleTemps,   // Figure 5
    Approbations,   // Figure 6
    TableauBord,    // Figure 7
    Modeles,        // Figure 8
    Utilisateurs    // Figure 9
};

// Décide quels écrans chaque rôle peut ouvrir (US-02, ENF-05).
// Babacar affiche les écrans ; le Routeur dit seulement oui ou non.
class Routeur {
public:
    // Écran ouvert juste après la connexion.
    static Ecran ecranAccueil(Role role);

    // true si ce rôle a le droit d'ouvrir cet écran.
    static bool peutAcceder(Role role, Ecran ecran);

    // Pareil, pour l'utilisateur connecté (non connecté : seulement Connexion).
    static bool peutAccederMaintenant(Ecran ecran);

    // Boutons du menu de gauche, dans l'ordre des mockups.
    // DetailProjet et Kanban n'y sont pas : on les ouvre depuis un projet.
    static QList<Ecran> menu(Role role);

    // Texte du bouton et du titre : "Projets", "Feuille de temps", ...
    static QString titre(Ecran ecran);

    // Titre de la fenêtre comme dans les mockups : "LAG Inc. — Projets".
    static QString titreFenetre(Ecran ecran);
};
