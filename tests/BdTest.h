#pragma once
// Outil de test (Bamba) : recrée la base lag_test à partir des scripts d'Almamy.

#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QTextStream>
#include <QtTest>
#include "commun/BaseDeDonnees.h"

namespace BdTest {

inline QString env(const char* nom, const QString& defaut)
{
    const QString v = qEnvironmentVariable(nom);
    return v.isEmpty() ? defaut : v;
}

// Exécute un script SQL instruction par instruction (une instruction finit par ';' en fin de ligne).
inline bool executerScript(const QString& chemin)
{
    QFile f(chemin);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Script introuvable :" << chemin;
        return false;
    }
    QTextStream in(&f);
    QString instruction;
    QSqlQuery q(BaseDeDonnees::connexion());
    while (!in.atEnd()) {
        const QString ligne = in.readLine();
        const QString propre = ligne.trimmed();
        if (propre.isEmpty() || propre.startsWith("--")) continue;
        instruction += ligne + "\n";
        if (propre.endsWith(';')) {
            instruction.replace("lag_gestion", "lag_test");
            if (!q.exec(instruction)) {
                qWarning() << "Erreur SQL :" << q.lastError().text() << "\n" << instruction;
                return false;
            }
            instruction.clear();
        }
    }
    return true;
}

// Recrée lag_test (schéma + données de démo) et s'y connecte.
inline bool preparer()
{
    const QString hote = env("LAG_TEST_HOTE", "127.0.0.1");
    const QString user = env("LAG_TEST_UTILISATEUR", "root");
    const QString mdp  = env("LAG_TEST_MDP", "");
    if (!BaseDeDonnees::ouvrirAvec(hote, 3306, "", user, mdp)) {
        qWarning() << "Connexion MySQL impossible :" << BaseDeDonnees::derniereErreur();
        return false;
    }
    const QString dossier = QString(LAG_SOURCE_DIR) + "/bd/";
    if (!executerScript(dossier + "schema.sql")) return false;
    if (!executerScript(dossier + "donnees_demo.sql")) return false;
    return BaseDeDonnees::ouvrirAvec(hote, 3306, "lag_test", user, mdp);
}

inline int compter(const QString& sql)
{
    QSqlQuery q(BaseDeDonnees::connexion());
    if (!q.exec(sql) || !q.next()) return -1;
    return q.value(0).toInt();
}

}
