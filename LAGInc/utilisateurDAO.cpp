#include "UtilisateurDAO.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

bool UtilisateurDAO::trouverParCourriel(const QString& courriel, Utilisateur& resultat)
{
    QSqlQuery requete;
    // Le ? sera remplacé par le courriel de façon sécurisée (voir explications)
    requete.prepare("SELECT id_utilisateur, prenom, nom, courriel, mot_de_passe_hash, "
        "id_role, statut_compte FROM UTILISATEUR WHERE courriel = ?");
    requete.addBindValue(courriel);

    // exec() lance la requête ; next() passe à la première ligne trouvée
    if (!requete.exec() || !requete.next()) {
        return false;   // erreur, ou aucun utilisateur avec ce courriel
    }

    // On copie chaque colonne dans l'objet Utilisateur (dans l'ordre du SELECT)
    resultat.setId(requete.value(0).toInt());
    resultat.setPrenom(requete.value(1).toString());
    resultat.setNom(requete.value(2).toString());
    resultat.setCourriel(requete.value(3).toString());
    resultat.setMotDePasseHash(requete.value(4).toString());
    resultat.setIdRole(requete.value(5).toInt());
    resultat.setStatutCompte(requete.value(6).toString());
    return true;
}

bool UtilisateurDAO::courrielExiste(const QString& courriel)
{
    QSqlQuery requete;
    requete.prepare("SELECT COUNT(*) FROM UTILISATEUR WHERE courriel = ?");
    requete.addBindValue(courriel);

    if (requete.exec() && requete.next()) {
        return requete.value(0).toInt() > 0;
    }
    return false;
}

bool UtilisateurDAO::creer(Utilisateur& utilisateur, QString& messageErreur)
{
    QSqlQuery requete;
    requete.prepare("INSERT INTO UTILISATEUR "
        "(prenom, nom, courriel, mot_de_passe_hash, id_role, statut_compte) "
        "VALUES (?, ?, ?, ?, ?, ?)");
    requete.addBindValue(utilisateur.getPrenom());
    requete.addBindValue(utilisateur.getNom());
    requete.addBindValue(utilisateur.getCourriel());
    requete.addBindValue(utilisateur.getMotDePasseHash());
    requete.addBindValue(utilisateur.getIdRole());
    requete.addBindValue(utilisateur.getStatutCompte());

    if (!requete.exec()) {
        messageErreur = requete.lastError().text();
        return false;
    }

    // Récupérer le numéro (id) que MySQL vient d'attribuer au nouveau compte
    QSqlQuery requeteId("SELECT LAST_INSERT_ID()");
    if (requeteId.next()) {
        utilisateur.setId(requeteId.value(0).toInt());
    }
    return true;
}