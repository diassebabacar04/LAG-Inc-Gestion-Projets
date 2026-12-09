#include "GabaritDao.h"

#include <QMap>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

QList<Gabarit> GabaritDao::lister()
{
    m_erreur.clear();
    QList<Gabarit> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT m.id_modele, m.nom, m.description, COUNT(t.id_modele_tache) "
              "FROM modele_projet m LEFT JOIN modele_tache t ON t.id_modele = m.id_modele "
              "GROUP BY m.id_modele, m.nom, m.description ORDER BY m.nom");
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) {
        Gabarit g;
        g.id = q.value(0).toInt();
        g.nom = q.value(1).toString();
        g.description = q.value(2).toString();
        g.nbTaches = q.value(3).toInt();
        liste.append(g);
    }
    return liste;
}

QList<TacheGabarit> GabaritDao::taches(int idModele)
{
    m_erreur.clear();
    QList<TacheGabarit> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT id_modele_tache, id_parent_modele_tache, titre, heures_estimees "
              "FROM modele_tache WHERE id_modele = :id ORDER BY id_modele_tache");
    q.bindValue(":id", idModele);
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) {
        TacheGabarit t;
        t.id = q.value(0).toInt();
        t.idParent = q.value(1).isNull() ? 0 : q.value(1).toInt();
        t.titre = q.value(2).toString();
        t.heuresEstimees = q.value(3).toDouble();
        liste.append(t);
    }
    return liste;
}

bool GabaritDao::nomExiste(const QString& nom)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT COUNT(*) FROM modele_projet WHERE nom = :nom");
    q.bindValue(":nom", nom);
    if (!q.exec() || !q.next()) { m_erreur = q.lastError().text(); return false; }
    return q.value(0).toInt() > 0;
}

int GabaritDao::creer(const QString& nom, const QString& description, const QList<TacheGabarit>& taches)
{
    m_erreur.clear();
    QSqlDatabase db = BaseDeDonnees::connexion();
    db.transaction();

    QSqlQuery q(db);
    q.prepare("INSERT INTO modele_projet (nom, description) VALUES (:nom, :desc)");
    q.bindValue(":nom", nom);
    q.bindValue(":desc", description);
    if (!q.exec()) { m_erreur = q.lastError().text(); db.rollback(); return 0; }
    const int idModele = q.lastInsertId().toInt();

    QMap<int, int> nouveauxId;   // id d'origine -> id dans le gabarit
    for (const TacheGabarit& t : taches) {
        QSqlQuery qt(db);
        qt.prepare("INSERT INTO modele_tache (id_modele, id_parent_modele_tache, titre, heures_estimees) "
                   "VALUES (:modele, :parent, :titre, :heures)");
        qt.bindValue(":modele", idModele);
        qt.bindValue(":parent", t.idParent ? QVariant(nouveauxId.value(t.idParent)) : QVariant());
        qt.bindValue(":titre", t.titre);
        qt.bindValue(":heures", t.heuresEstimees);
        if (!qt.exec()) { m_erreur = qt.lastError().text(); db.rollback(); return 0; }
        nouveauxId.insert(t.id, qt.lastInsertId().toInt());
    }
    db.commit();
    return idModele;
}

bool GabaritDao::supprimer(int idModele)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM modele_projet WHERE id_modele = :id");
    q.bindValue(":id", idModele);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}
