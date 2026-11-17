#pragma once
#include "Utilisateur.h"

// ACCÈS AUX DONNÉES : toutes les requêtes SQL sur la table UTILISATEUR
class UtilisateurDAO
{
public:
    // Cherche un utilisateur par son courriel.
    // Retourne true et remplit "resultat" s'il existe, sinon false.
    static bool trouverParCourriel(const QString& courriel, Utilisateur& resultat);

    // Retourne true si ce courriel est déjà utilisé par un compte
    static bool courrielExiste(const QString& courriel);

    // Enregistre un nouvel utilisateur dans la base.
    // Retourne true si l'insertion a réussi, sinon false avec la raison dans messageErreur.
    static bool creer(Utilisateur& utilisateur, QString& messageErreur);
};