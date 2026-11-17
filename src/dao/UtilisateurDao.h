#pragma once

#include <optional>
#include <QString>
#include "../modele/Utilisateur.h"

// Seul endroit qui lit la table utilisateur. Requêtes préparées seulement (ENF-04).
class UtilisateurDao {
public:
    // Retourne l'utilisateur, ou rien s'il n'existe pas ou si la requête échoue.
    std::optional<Utilisateur> trouverParCourriel(const QString& courriel);

    // Vide si tout va bien, sinon le message d'erreur de MySQL.
    QString derniereErreur() const { return m_erreur; }

private:
    QString m_erreur;
};
