#include "TacheDao.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

namespace {

const char* SELECT_TACHE =
    "SELECT t.id_tache, t.id_projet, t.id_tache_parent, t.titre, t.description, "
    "       t.heures_estimees, t.statut, a.id_utilisateur, u.prenom, u.nom, p.code "
    "FROM tache t "
    "JOIN projet p ON p.id_projet = t.id_projet "
    "LEFT JOIN affectation a ON a.id_tache = t.id_tache "
    "LEFT JOIN utilisateur u ON u.id_utilisateur = a.id_utilisateur ";

Tache lire(const QSqlQuery& q)
{
    Tache t;
    t.id             = q.value(0).toInt();
    t.idProjet       = q.value(1).toInt();
    t.idParent       = q.value(2).isNull() ? 0 : q.value(2).toInt();
    t.titre          = q.value(3).toString();
    t.description    = q.value(4).toString();
    t.heuresEstimees = q.value(5).toDouble();
    t.statut         = Statut::depuisBd(q.value(6).toString());
    if (!q.value(7).isNull()) {
        const QString prenom = q.value(8).toString();
        const QString nom = q.value(9).toString();
        t.idAssigne        = q.value(7).toInt();
        t.nomAssigne       = prenom.left(1) + ". " + nom;
        t.initialesAssigne = (prenom.left(1) + nom.left(1)).toUpper();
    }
    t.codeProjet = q.value(10).toString();
    return t;
}

}

QList<Tache> TacheDao::lister(const QString& condition, int idParam)
{
    m_erreur.clear();
    QList<Tache> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(QString(SELECT_TACHE) + condition + " ORDER BY t.id_tache");
    q.bindValue(":id", idParam);
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) liste.append(lire(q));
    return liste;
}

QList<Tache> TacheDao::listerParProjet(int idProjet)
{
    return lister("WHERE t.id_projet = :id", idProjet);
}

std::optional<Tache> TacheDao::trouver(int idTache)
{
    const QList<Tache> liste = lister("WHERE t.id_tache = :id", idTache);
    if (liste.isEmpty()) return std::nullopt;
    return liste.first();
}

int TacheDao::creer(const Tache& tache)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("INSERT INTO tache (id_projet, id_tache_parent, titre, description, heures_estimees, statut) "
              "VALUES (:projet, :parent, :titre, :desc, :heures, :statut)");
    q.bindValue(":projet", tache.idProjet);
    q.bindValue(":parent", tache.idParent > 0 ? QVariant(tache.idParent) : QVariant());
    q.bindValue(":titre", tache.titre);
    q.bindValue(":desc", tache.description);
    q.bindValue(":heures", tache.heuresEstimees);
    q.bindValue(":statut", Statut::versBd(tache.statut));
    if (!q.exec()) { m_erreur = q.lastError().text(); return 0; }
    return q.lastInsertId().toInt();
}

bool TacheDao::changerStatut(int idTache, StatutTache statut)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE tache SET statut = :statut WHERE id_tache = :id");
    q.bindValue(":statut", Statut::versBd(statut));
    q.bindValue(":id", idTache);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool TacheDao::assigner(int idTache, int idEmploye)
{
    m_erreur.clear();
    QSqlDatabase db = BaseDeDonnees::connexion();
    db.transaction();

    QSqlQuery retirer(db);
    retirer.prepare("DELETE FROM affectation WHERE id_tache = :tache");
    retirer.bindValue(":tache", idTache);

    QSqlQuery ajouter(db);
    ajouter.prepare("INSERT INTO affectation (id_tache, id_utilisateur, date_affectation) "
                    "VALUES (:tache, :employe, CURDATE())");
    ajouter.bindValue(":tache", idTache);
    ajouter.bindValue(":employe", idEmploye);

    if (!retirer.exec() || !ajouter.exec()) {
        m_erreur = retirer.lastError().text() + ajouter.lastError().text();
        db.rollback();
        return false;
    }
    return db.commit();
}

bool TacheDao::modifier(int idTache, const QString& titre, const QString& description, double heures)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE tache SET titre = :titre, description = :desc, heures_estimees = :heures "
              "WHERE id_tache = :id");
    q.bindValue(":titre", titre);
    q.bindValue(":desc", description);
    q.bindValue(":heures", heures);
    q.bindValue(":id", idTache);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool TacheDao::supprimer(int idTache)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM tache WHERE id_tache = :id");
    q.bindValue(":id", idTache);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

bool TacheDao::retirerAssignation(int idTache)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM affectation WHERE id_tache = :id");
    q.bindValue(":id", idTache);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

QList<Tache> TacheDao::listerPourEmploye(int idEmploye)
{
    return lister("WHERE a.id_utilisateur = :id", idEmploye);
}
