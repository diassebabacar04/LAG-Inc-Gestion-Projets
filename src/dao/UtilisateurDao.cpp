#include "UtilisateurDao.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

std::optional<Utilisateur> UtilisateurDao::trouverParCourriel(const QString& courriel)
{
    m_erreur.clear();

    QSqlQuery requete(BaseDeDonnees::connexion());
    requete.prepare(
        "SELECT u.id_utilisateur, u.nom, u.prenom, u.courriel, "
        "       u.mot_de_passe_hash, u.actif, r.nom_role "
        "FROM utilisateur u "
        "JOIN role r ON r.id_role = u.id_role "
        "WHERE u.courriel = :courriel");
    requete.bindValue(":courriel", courriel);

    if (!requete.exec()) {
        m_erreur = requete.lastError().text();
        return std::nullopt;
    }
    if (!requete.next()) {
        return std::nullopt;   // aucun compte avec ce courriel
    }

    Utilisateur u;
    u.id             = requete.value(0).toInt();
    u.nom            = requete.value(1).toString();
    u.prenom         = requete.value(2).toString();
    u.courriel       = requete.value(3).toString();
    u.motDePasseHash = requete.value(4).toString();
    u.actif          = requete.value(5).toBool();
    u.role           = roleDepuisTexte(requete.value(6).toString());
    return u;
}
