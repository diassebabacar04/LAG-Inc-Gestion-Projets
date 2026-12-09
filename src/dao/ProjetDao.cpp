#include "ProjetDao.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

namespace {

const char* SELECT_PROJET =
    "SELECT p.id_projet, p.id_gestionnaire, u.prenom, u.nom, p.code, p.nom, "
    "       p.description, p.heures_prevues, p.date_debut, p.date_fin, p.statut "
    "FROM projet p "
    "JOIN utilisateur u ON u.id_utilisateur = p.id_gestionnaire ";

Projet lire(const QSqlQuery& q)
{
    Projet p;
    p.id              = q.value(0).toInt();
    p.idGestionnaire  = q.value(1).toInt();
    p.nomGestionnaire = q.value(2).toString().left(1) + ". " + q.value(3).toString();
    p.code            = q.value(4).toString();
    p.nom             = q.value(5).toString();
    p.description     = q.value(6).toString();
    p.heuresPrevues   = q.value(7).toDouble();
    p.dateDebut       = q.value(8).toDate();
    p.dateFin         = q.value(9).toDate();
    p.statut          = q.value(10).toString();
    return p;
}

}

QList<Projet> ProjetDao::lister(const QString& condition, int idParam)
{
    m_erreur.clear();
    QList<Projet> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(QString(SELECT_PROJET) + condition + " ORDER BY p.code");
    if (idParam > 0) q.bindValue(":id", idParam);
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) liste.append(lire(q));
    return liste;
}

QList<Projet> ProjetDao::listerTous()
{
    return lister("", 0);
}

QList<Projet> ProjetDao::listerPourEmploye(int idEmploye)
{
    return lister("WHERE p.id_projet IN ("
                  "  SELECT t.id_projet FROM tache t "
                  "  JOIN affectation a ON a.id_tache = t.id_tache "
                  "  WHERE a.id_utilisateur = :id)", idEmploye);
}

std::optional<Projet> ProjetDao::trouver(int id)
{
    const QList<Projet> liste = lister("WHERE p.id_projet = :id", id);
    if (liste.isEmpty()) return std::nullopt;
    return liste.first();
}

bool ProjetDao::codeExiste(const QString& code)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT COUNT(*) FROM projet WHERE UPPER(code) = UPPER(:code)");
    q.bindValue(":code", code);
    if (!q.exec() || !q.next()) { m_erreur = q.lastError().text(); return false; }
    return q.value(0).toInt() > 0;
}

int ProjetDao::creer(const Projet& projet)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("INSERT INTO projet (id_gestionnaire, code, nom, description, heures_prevues, "
              "                    date_debut, date_fin, statut) "
              "VALUES (:gest, :code, :nom, :desc, :heures, :debut, :fin, :statut)");
    q.bindValue(":gest", projet.idGestionnaire);
    q.bindValue(":code", projet.code);
    q.bindValue(":nom", projet.nom);
    q.bindValue(":desc", projet.description);
    q.bindValue(":heures", projet.heuresPrevues);
    q.bindValue(":debut", projet.dateDebut);
    q.bindValue(":fin", projet.dateFin);
    q.bindValue(":statut", projet.statut);
    if (!q.exec()) { m_erreur = q.lastError().text(); return 0; }
    return q.lastInsertId().toInt();
}

bool ProjetDao::changerStatut(int id, const QString& statut)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE projet SET statut = :statut WHERE id_projet = :id");
    q.bindValue(":statut", statut);
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool ProjetDao::supprimer(int id)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM projet WHERE id_projet = :id");
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

bool ProjetDao::lierGabarit(int idProjet, int idModele)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE projet SET id_modele = :modele WHERE id_projet = :id");
    q.bindValue(":modele", idModele);
    q.bindValue(":id", idProjet);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}
