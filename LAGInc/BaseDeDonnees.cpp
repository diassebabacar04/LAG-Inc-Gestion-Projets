#include "BaseDeDonnees.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSettings>
#include <QFile>

bool BaseDeDonnees::ouvrir(QString& messageErreur)
{
    // 1. Vérifier que le fichier de configuration existe
    if (!QFile::exists("config.ini")) {
        messageErreur = "Le fichier config.ini est introuvable.";
        return false;
    }

    // 2. Lire les paramètres de connexion dans config.ini
    QSettings config("config.ini", QSettings::IniFormat);
    QString pilote = config.value("BaseDeDonnees/pilote").toString();
    QString serveur = config.value("BaseDeDonnees/serveur", "localhost").toString();
    QString port = config.value("BaseDeDonnees/port", "3306").toString();
    QString nomBase = config.value("BaseDeDonnees/nom").toString();
    QString utilisateur = config.value("BaseDeDonnees/utilisateur").toString();
    QString motDePasse = config.value("BaseDeDonnees/motDePasse").toString();

    // 3. Construire la « chaîne de connexion » ODBC
    QString chaine = QString("DRIVER={%1};SERVER=%2;PORT=%3;DATABASE=%4;UID=%5;PWD={%6};CHARSET=utf8mb4;")
        .arg(pilote, serveur, port, nomBase, utilisateur, motDePasse);

    // 4. Créer la connexion avec le pilote ODBC de Qt, puis l'ouvrir
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName(chaine);

    if (!db.open()) {
        messageErreur = db.lastError().text();
        return false;
    }
    return true;
}