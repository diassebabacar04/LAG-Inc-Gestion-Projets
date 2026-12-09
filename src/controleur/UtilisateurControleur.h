#pragma once

#include <QList>
#include "../modele/Utilisateur.h"

enum class ResultatCompte { Succes, NonAutorise, ChampsManquants, CourrielInvalide, CourrielDejaUtilise, ErreurBD };

// Gestion des comptes par l'administrateur (sprint 4 : demandes d'inscription ; sprint 5 : US-05).
// Chaque méthode vérifie que la session est celle d'un administrateur (US-02, ENF-05).
class UtilisateurControleur {
public:
    QList<Utilisateur> listerDemandes();
    QList<Utilisateur> listerTous();

    // role : Gestionnaire ou Employe seulement (un seul administrateur).
    bool accepter(int idDemande, Role role);
    bool refuser(int idDemande);

    // US-05 : changer les informations (le nouveau rôle s'applique à la prochaine connexion).
    // Le rôle Administrateur ne se donne pas et ne se retire pas (un seul administrateur).
    ResultatCompte modifier(int id, const QString& nom, const QString& prenom,
                            const QString& courriel, Role role);
    // US-05 : désactivation définitive (un compte désactivé ne se réactive pas).
    bool desactiver(int id);

    static QString message(ResultatCompte resultat);

private:
    static bool estAdmin();
};
