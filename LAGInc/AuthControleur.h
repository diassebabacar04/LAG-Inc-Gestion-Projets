#pragma once
#include <QString>
#include "Utilisateur.h"

// CONTRÔLEUR : règles d'affaires de la connexion et de la création de compte
class AuthControleur
{
public:
    // Vérifie le courriel et le mot de passe.
    // true  : connexion acceptée, utilisateurConnecte est rempli
    // false : refusée, la raison est dans messageErreur
    static bool connecter(const QString& courriel, const QString& motDePasse,
        Utilisateur& utilisateurConnecte, QString& messageErreur);

    // Valide le formulaire d'inscription et crée le compte (statut EN_ATTENTE)
    static bool creerCompte(const QString& prenom, const QString& nom,
        const QString& courriel, const QString& motDePasse,
        const QString& confirmation, int idRoleDemande,
        QString& messageErreur);

    // Transforme un mot de passe en empreinte SHA-256 (comme SHA2(...,256) dans MySQL)
    static QString hacherMotDePasse(const QString& motDePasse);

private:
    static bool courrielValide(const QString& courriel);
    static bool motDePasseRobuste(const QString& motDePasse);
};