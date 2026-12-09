#pragma once

#include <QSqlDatabase>
#include <QString>

// Connexion unique à MySQL (responsable : Bamba).
class BaseDeDonnees {
public:
    // Lit config.ini à côté de l'exécutable (section [bd]).
    static bool ouvrir();

    // Ouvre avec des paramètres donnés (utilisé par les tests). base vide = serveur seulement.
    static bool ouvrirAvec(const QString& hote, int port, const QString& base,
                           const QString& utilisateur, const QString& motDePasse);

    static QSqlDatabase connexion();
    static QString derniereErreur();

private:
    static QString s_erreur;
};
