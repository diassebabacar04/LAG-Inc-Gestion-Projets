// Tests de la base (Bamba + Almamy) : les scripts passent et les données de démo sont correctes.
#include "BdTest.h"

class TestBd : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() { QVERIFY(BdTest::preparer()); }

    void troisRoles()
    {
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM role"), 3);
    }

    void scriptRejouable()
    {
        QVERIFY(BdTest::preparer());   // deuxième exécution de suite : aucune erreur
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM role"), 3);
    }

    void donneesDemo_unSeulAdmin()
    {
        QCOMPARE(BdTest::compter(
            "SELECT COUNT(*) FROM utilisateur u JOIN role r ON r.id_role = u.id_role "
            "WHERE r.nom_role = 'Administrateur'"), 1);
        QCOMPARE(BdTest::compter(
            "SELECT COUNT(*) FROM utilisateur u JOIN role r ON r.id_role = u.id_role "
            "WHERE r.nom_role = 'Administrateur' AND u.courriel = 'admin@lag.com'"), 1);
    }

    void donneesDemo_uneDemande()
    {
        QCOMPARE(BdTest::compter(
            "SELECT COUNT(*) FROM utilisateur WHERE id_role IS NULL "
            "AND courriel = 'kndiaye@lag.com' AND actif = 0"), 1);
    }

    void donneesDemo_cinqStatuts()
    {
        QCOMPARE(BdTest::compter(
            "SELECT COUNT(DISTINCT t.statut) FROM tache t JOIN projet p ON p.id_projet = t.id_projet "
            "WHERE p.code = 'PRJ-001'"), 5);
    }

    void statutInconnu_refuse()
    {
        QSqlQuery q(BaseDeDonnees::connexion());
        QVERIFY(!q.exec("INSERT INTO tache (id_projet, titre, heures_estimees, statut) "
                        "VALUES (1, 'X', 1, 'Active')"));
    }
};

QTEST_GUILESS_MAIN(TestBd)
#include "test_bd.moc"
