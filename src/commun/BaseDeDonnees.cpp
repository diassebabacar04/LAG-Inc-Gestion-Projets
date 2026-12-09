#include "BaseDeDonnees.h"

#include <QCoreApplication>
#include <QSettings>
#include <QSqlError>

QString BaseDeDonnees::s_erreur;

bool BaseDeDonnees::ouvrir()
{
    const QString chemin = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings config(chemin, QSettings::IniFormat);
    return ouvrirAvec(config.value("bd/hote", "localhost").toString(),
                      config.value("bd/port", 3306).toInt(),
                      config.value("bd/base", "lag_gestion").toString(),
                      config.value("bd/utilisateur", "root").toString(),
                      config.value("bd/mot_de_passe", "").toString());
}

bool BaseDeDonnees::ouvrirAvec(const QString& hote, int port, const QString& base,
                               const QString& utilisateur, const QString& motDePasse)
{
    QSqlDatabase db = QSqlDatabase::contains()
        ? QSqlDatabase::database(QSqlDatabase::defaultConnection, false)
        : QSqlDatabase::addDatabase("QMYSQL");
    db.close();
    db.setHostName(hote);
    db.setPort(port);
    db.setDatabaseName(base);
    db.setUserName(utilisateur);
    db.setPassword(motDePasse);

    if (!db.open()) {
        s_erreur = db.lastError().text();
        return false;
    }
    s_erreur.clear();
    return true;
}

QSqlDatabase BaseDeDonnees::connexion()
{
    return QSqlDatabase::database();
}

QString BaseDeDonnees::derniereErreur()
{
    return s_erreur;
}
