// Tests de liaison entre l'application et la base (#47, Bamba).
// Les 6 cas du plan commun du sprint 3, avec l'exemple de l'utilisateur.
#include "BdTest.h"
#include "controleur/AuthControleur.h"
#include "controleur/Session.h"
#include "dao/UtilisateurDao.h"

class TestLiaisonBd : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() { QVERIFY(BdTest::preparer()); }
    void init() { Session::instance().fermer(); }

    void cas1_connexionOuverte()
    {
        QVERIFY(BaseDeDonnees::connexion().isOpen());
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM role"), 3);
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM utilisateur"), 5);
    }

    void cas2_adminTrouve()
    {
        const auto u = UtilisateurDao().trouverParCourriel("admin@lag.com");
        QVERIFY(u.has_value());
        QCOMPARE(u->role, Role::Administrateur);
    }

    void cas3_employeSeConnecte()
    {
        QCOMPARE(AuthControleur().connecter("asylla@lag.com", "Demo123!"), ResultatConnexion::Succes);
        QVERIFY(Session::instance().estConnecte());
        QCOMPARE(Session::instance().utilisateur().role, Role::Employe);
    }

    void cas4_compteInactifRefuse()
    {
        QCOMPARE(AuthControleur().connecter("abenbrahim@lag.com", "Demo123!"), ResultatConnexion::Echec);
    }

    void cas5_mauvaisMotDePasse()
    {
        QCOMPARE(AuthControleur().connecter("asylla@lag.com", "mauvais"), ResultatConnexion::Echec);
    }

    void cas6_courrielInexistant()
    {
        QCOMPARE(AuthControleur().connecter("personne@lag.com", "Demo123!"), ResultatConnexion::Echec);
    }

    void scriptRejouable()   // Almamy : le script passe deux fois de suite
    {
        QVERIFY(BdTest::preparer());
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM projet"), 3);
    }
};

QTEST_GUILESS_MAIN(TestLiaisonBd)
#include "test_liaison_bd.moc"
