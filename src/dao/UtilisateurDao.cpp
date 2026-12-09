#include "UtilisateurDao.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

namespace {

const char* SELECT_UTILISATEUR =
    "SELECT u.id_utilisateur, u.nom, u.prenom, u.courriel, "
    "       u.mot_de_passe_hash, u.actif, r.nom_role "
    "FROM utilisateur u "
    "LEFT JOIN role r ON r.id_role = u.id_role ";

Utilisateur lire(const QSqlQuery& q)
{
    Utilisateur u;
    u.id             = q.value(0).toInt();
    u.nom            = q.value(1).toString();
    u.prenom         = q.value(2).toString();
    u.courriel       = q.value(3).toString();
    u.motDePasseHash = q.value(4).toString();
    u.actif          = q.value(5).toBool();
    u.enAttente      = q.value(6).isNull();
    u.role           = roleDepuisTexte(q.value(6).toString());
    return u;
}

}

std::optional<Utilisateur> UtilisateurDao::trouverParCourriel(const QString& courriel)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(QString(SELECT_UTILISATEUR) + "WHERE u.courriel = :courriel");
    q.bindValue(":courriel", courriel);
    if (!q.exec()) { m_erreur = q.lastError().text(); return std::nullopt; }
    if (!q.next()) return std::nullopt;
    return lire(q);
}

std::optional<Utilisateur> UtilisateurDao::trouver(int id)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(QString(SELECT_UTILISATEUR) + "WHERE u.id_utilisateur = :id");
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return std::nullopt; }
    if (!q.next()) return std::nullopt;
    return lire(q);
}

bool UtilisateurDao::courrielExiste(const QString& courriel)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT COUNT(*) FROM utilisateur WHERE LOWER(courriel) = LOWER(:courriel)");
    q.bindValue(":courriel", courriel);
    if (!q.exec() || !q.next()) { m_erreur = q.lastError().text(); return false; }
    return q.value(0).toInt() > 0;
}

int UtilisateurDao::creerDemande(const QString& nom, const QString& prenom,
                                 const QString& courriel, const QString& motDePasse)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("INSERT INTO utilisateur (id_role, nom, prenom, courriel, mot_de_passe_hash, actif) "
              "VALUES (NULL, :nom, :prenom, :courriel, :mdp, 0)");
    q.bindValue(":nom", nom);
    q.bindValue(":prenom", prenom);
    q.bindValue(":courriel", courriel);
    q.bindValue(":mdp", motDePasse);
    if (!q.exec()) { m_erreur = q.lastError().text(); return 0; }
    return q.lastInsertId().toInt();
}

QList<Utilisateur> UtilisateurDao::lister(const QString& condition)
{
    m_erreur.clear();
    QList<Utilisateur> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(QString(SELECT_UTILISATEUR) + condition + " ORDER BY u.nom, u.prenom");
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) liste.append(lire(q));
    return liste;
}

QList<Utilisateur> UtilisateurDao::listerTous()
{
    return lister("WHERE u.id_role IS NOT NULL");
}

QList<Utilisateur> UtilisateurDao::listerDemandes()
{
    return lister("WHERE u.id_role IS NULL");
}

QList<Utilisateur> UtilisateurDao::listerEmployesActifs()
{
    return lister("WHERE r.nom_role = 'Employe' AND u.actif = 1");
}

bool UtilisateurDao::accepter(int id, Role role)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE utilisateur "
              "SET id_role = (SELECT id_role FROM role WHERE nom_role = :role), actif = 1 "
              "WHERE id_utilisateur = :id AND id_role IS NULL");
    q.bindValue(":role", roleVersBd(role));
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

bool UtilisateurDao::refuser(int id)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM utilisateur WHERE id_utilisateur = :id AND id_role IS NULL");
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

bool UtilisateurDao::modifier(int id, const QString& nom, const QString& prenom,
                              const QString& courriel, Role role)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE utilisateur SET nom = :nom, prenom = :prenom, courriel = :courriel, "
              "id_role = (SELECT id_role FROM role WHERE nom_role = :role) "
              "WHERE id_utilisateur = :id AND id_role IS NOT NULL");
    q.bindValue(":nom", nom);
    q.bindValue(":prenom", prenom);
    q.bindValue(":courriel", courriel);
    q.bindValue(":role", roleVersBd(role));
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool UtilisateurDao::desactiver(int id)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE utilisateur SET actif = 0 WHERE id_utilisateur = :id AND id_role IS NOT NULL");
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

bool UtilisateurDao::changerMotDePasse(int id, const QString& motDePasse)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE utilisateur SET mot_de_passe_hash = :mdp WHERE id_utilisateur = :id");
    q.bindValue(":mdp", motDePasse);
    q.bindValue(":id", id);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}
