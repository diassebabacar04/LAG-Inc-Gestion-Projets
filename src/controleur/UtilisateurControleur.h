#pragma once

#include <QList>
#include "../modele/Utilisateur.h"

// Gestion des comptes par l'administrateur (sprint 4 : demandes d'inscription).
// Chaque méthode vérifie que la session est celle d'un administrateur (US-02, ENF-05).
class UtilisateurControleur {
public:
    QList<Utilisateur> listerDemandes();
    QList<Utilisateur> listerTous();

    // role : Gestionnaire ou Employe seulement (un seul administrateur).
    bool accepter(int idDemande, Role role);
    bool refuser(int idDemande);

private:
    static bool estAdmin();
};
