#pragma once
#include <QString>

// Gère la connexion à la base MySQL (une seule pour toute l'application)
class BaseDeDonnees
{
public:
    // Ouvre la connexion. Retourne true si tout va bien,
    // sinon false, avec la raison de l'échec dans messageErreur.
    static bool ouvrir(QString& messageErreur);
};