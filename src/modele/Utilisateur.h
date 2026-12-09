#pragma once

#include <QString>
#include "Role.h"

// Une ligne de la table utilisateur (diagramme de BD du sprint 1).
struct Utilisateur {
    int id = 0;
    QString nom;
    QString prenom;
    QString courriel;
    QString motDePasseHash;   // colonne mot_de_passe_hash (sprint 3-4 : mot de passe en clair)
    Role role = Role::Employe;
    bool actif = true;
    bool enAttente = false;   // sprint 4 : demande d'inscription (id_role NULL)

    // "A. Sylla", comme dans les mockups.
    QString nomAffiche() const { return prenom.left(1) + ". " + nom; }

    // "AS" : initiales affichées sur les cartes du Kanban.
    QString initiales() const { return (prenom.left(1) + nom.left(1)).toUpper(); }
};
