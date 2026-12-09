#include "TempsDao.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include "../commun/BaseDeDonnees.h"

namespace {

const QString SELECT_FEUILLE =
    "SELECT f.id_feuille, f.id_utilisateur, e.prenom, e.nom, f.debut_semaine, f.statut, "
    "       f.commentaire_rejet, g.prenom, g.nom, f.date_decision, "
    "       (SELECT COALESCE(SUM(s.nb_heures), 0) FROM saisie_heures s WHERE s.id_feuille = f.id_feuille) "
    "FROM feuille_temps f "
    "JOIN utilisateur e ON e.id_utilisateur = f.id_utilisateur "
    "LEFT JOIN utilisateur g ON g.id_utilisateur = f.id_gestionnaire_validation ";

FeuilleTemps lire(const QSqlQuery& q)
{
    FeuilleTemps f;
    f.id = q.value(0).toInt();
    f.idEmploye = q.value(1).toInt();
    f.nomEmploye = q.value(2).toString().left(1) + ". " + q.value(3).toString();
    f.debutSemaine = q.value(4).toDate();
    f.statut = q.value(5).toString();
    f.commentaireRejet = q.value(6).toString();
    if (!q.value(8).isNull()) f.nomValidateur = q.value(7).toString().left(1) + ". " + q.value(8).toString();
    f.dateDecision = q.value(9).toDateTime();
    f.total = q.value(10).toDouble();
    return f;
}

} // namespace

std::optional<FeuilleTemps> TempsDao::trouver(int idEmploye, const QDate& lundi)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(SELECT_FEUILLE + "WHERE f.id_utilisateur = :id AND f.debut_semaine = :lundi");
    q.bindValue(":id", idEmploye);
    q.bindValue(":lundi", lundi);
    if (!q.exec()) { m_erreur = q.lastError().text(); return std::nullopt; }
    if (!q.next()) return std::nullopt;
    return lire(q);
}

std::optional<FeuilleTemps> TempsDao::trouverParId(int idFeuille)
{
    const QList<FeuilleTemps> l = lister("WHERE f.id_feuille = :id", idFeuille);
    if (l.isEmpty()) return std::nullopt;
    return l.first();
}

QList<FeuilleTemps> TempsDao::soumisesPour(int idGestionnaire)
{
    return lister("WHERE f.statut = 'Soumise' AND EXISTS ("
                  "  SELECT 1 FROM saisie_heures s JOIN tache t ON t.id_tache = s.id_tache "
                  "  JOIN projet p ON p.id_projet = t.id_projet "
                  "  WHERE s.id_feuille = f.id_feuille AND p.id_gestionnaire = :id) "
                  "ORDER BY f.debut_semaine, e.nom", idGestionnaire);
}

QList<FeuilleTemps> TempsDao::lister(const QString& condition, int idParam)
{
    m_erreur.clear();
    QList<FeuilleTemps> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare(SELECT_FEUILLE + condition);
    q.bindValue(":id", idParam);
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) liste.append(lire(q));
    return liste;
}

int TempsDao::creerFeuille(int idEmploye, const QDate& lundi)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("INSERT INTO feuille_temps (id_utilisateur, debut_semaine, fin_semaine, statut) "
              "VALUES (:id, :debut, :fin, 'Brouillon')");
    q.bindValue(":id", idEmploye);
    q.bindValue(":debut", lundi);
    q.bindValue(":fin", lundi.addDays(6));
    if (!q.exec()) { m_erreur = q.lastError().text(); return 0; }
    return q.lastInsertId().toInt();
}

bool TempsDao::changerStatut(int idFeuille, const QString& statut)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE feuille_temps SET statut = :statut WHERE id_feuille = :id");
    q.bindValue(":statut", statut);
    q.bindValue(":id", idFeuille);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool TempsDao::decider(int idFeuille, const QString& statut, int idGestionnaire, const QString& commentaire)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("UPDATE feuille_temps SET statut = :statut, id_gestionnaire_validation = :gest, "
              "commentaire_rejet = :comm, date_decision = NOW() WHERE id_feuille = :id");
    q.bindValue(":statut", statut);
    q.bindValue(":gest", idGestionnaire);
    q.bindValue(":comm", commentaire.isEmpty() ? QVariant() : QVariant(commentaire));
    q.bindValue(":id", idFeuille);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return q.numRowsAffected() == 1;
}

QList<Saisie> TempsDao::saisies(int idFeuille)
{
    m_erreur.clear();
    QList<Saisie> liste;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT id_saisie, id_feuille, id_tache, date_travail, nb_heures, commentaire "
              "FROM saisie_heures WHERE id_feuille = :id ORDER BY id_tache, date_travail");
    q.bindValue(":id", idFeuille);
    if (!q.exec()) { m_erreur = q.lastError().text(); return liste; }
    while (q.next()) {
        Saisie s;
        s.id = q.value(0).toInt();
        s.idFeuille = q.value(1).toInt();
        s.idTache = q.value(2).toInt();
        s.date = q.value(3).toDate();
        s.heures = q.value(4).toDouble();
        s.commentaire = q.value(5).toString();
        liste.append(s);
    }
    return liste;
}

bool TempsDao::enregistrer(int idFeuille, int idTache, const QDate& date, double heures, const QString& commentaire)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("INSERT INTO saisie_heures (id_feuille, id_tache, date_travail, nb_heures, commentaire) "
              "VALUES (:feuille, :tache, :date, :heures, :comm) "
              "ON DUPLICATE KEY UPDATE nb_heures = VALUES(nb_heures), commentaire = VALUES(commentaire)");
    q.bindValue(":feuille", idFeuille);
    q.bindValue(":tache", idTache);
    q.bindValue(":date", date);
    q.bindValue(":heures", heures);
    q.bindValue(":comm", commentaire.isEmpty() ? QVariant() : QVariant(commentaire));
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

bool TempsDao::effacer(int idFeuille, int idTache, const QDate& date)
{
    m_erreur.clear();
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("DELETE FROM saisie_heures WHERE id_feuille = :feuille AND id_tache = :tache AND date_travail = :date");
    q.bindValue(":feuille", idFeuille);
    q.bindValue(":tache", idTache);
    q.bindValue(":date", date);
    if (!q.exec()) { m_erreur = q.lastError().text(); return false; }
    return true;
}

QMap<int, double> TempsDao::heuresParTache()
{
    m_erreur.clear();
    QMap<int, double> heures;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT id_tache, SUM(nb_heures) FROM saisie_heures GROUP BY id_tache");
    if (!q.exec()) { m_erreur = q.lastError().text(); return heures; }
    while (q.next()) heures.insert(q.value(0).toInt(), q.value(1).toDouble());
    return heures;
}

double TempsDao::heuresEmploye(int idEmploye, const QDate& debut, const QDate& fin)
{
    double total = 0;
    for (double h : heuresParProjet(idEmploye, debut, fin)) total += h;
    return total;
}

QMap<QString, double> TempsDao::heuresParProjet(int idEmploye, const QDate& debut, const QDate& fin)
{
    m_erreur.clear();
    QMap<QString, double> heures;
    QSqlQuery q(BaseDeDonnees::connexion());
    q.prepare("SELECT p.code, SUM(s.nb_heures) FROM saisie_heures s "
              "JOIN feuille_temps f ON f.id_feuille = s.id_feuille "
              "JOIN tache t ON t.id_tache = s.id_tache "
              "JOIN projet p ON p.id_projet = t.id_projet "
              "WHERE f.id_utilisateur = :id AND s.date_travail BETWEEN :debut AND :fin "
              "GROUP BY p.code ORDER BY p.code");
    q.bindValue(":id", idEmploye);
    q.bindValue(":debut", debut);
    q.bindValue(":fin", fin);
    if (!q.exec()) { m_erreur = q.lastError().text(); return heures; }
    while (q.next()) heures.insert(q.value(0).toString(), q.value(1).toDouble());
    return heures;
}
