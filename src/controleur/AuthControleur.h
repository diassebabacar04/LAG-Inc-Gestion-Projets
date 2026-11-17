#pragma once

#include <QString>

enum class ResultatConnexion { Succes, Echec, ErreurBD };

// Connexion et déconnexion (US-01). Appelé par l'écran Connexion.
class AuthControleur {
public:
    ResultatConnexion connecter(const QString& courriel, const QString& motDePasse);
    void deconnecter();

    // Message à afficher sous le formulaire (vide si succès).
    // Même message pour un compte inconnu, désactivé ou un mauvais mot de passe (ENF-07).
    static QString message(ResultatConnexion resultat);
};
