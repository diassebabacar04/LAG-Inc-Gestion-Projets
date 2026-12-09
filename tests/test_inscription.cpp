// Tests inscription + validation par l'admin (backend Aziz, sprint 4).
#include "BdTest.h"
#include "controleur/AuthControleur.h"
#include "controleur/Session.h"
#include "controleur/UtilisateurControleur.h"
#include "dao/UtilisateurDao.h"

static int idDe(const QString& courriel)
{
    const auto u = UtilisateurDao().trouverParCourriel(courriel);
    return u ? u->id : 0;
}

static void sessionComme(const QString& courriel)
{
    Session::instance().ouvrir(*UtilisateurDao().trouverParCourriel(courriel));
}

class TestInscription : public QObject {
    Q_OBJECT
private slots:
    void init()
    {
        QVERIFY(BdTest::preparer());
        Session::instance().fermer();
    }

    void inscrire_creeDemande()
    {
        AuthControleur auth;
        QCOMPARE(auth.inscrire("Traore", "Moussa", "mtraore@lag.com", "Secret1!"), ResultatInscription::Succes);
        QCOMPARE(auth.connecter("mtraore@lag.com", "Secret1!"), ResultatConnexion::EnAttente);
        QVERIFY(!Session::instance().estConnecte());
        QCOMPARE(AuthControleur::message(ResultatConnexion::EnAttente),
                 QString("Compte en attente de validation par l'administrateur."));
    }

    void inscrire_courrielNormalise()
    {
        AuthControleur auth;
        QCOMPARE(auth.inscrire("Traore", "Moussa", "  MTraore@LAG.com ", "Secret1!"), ResultatInscription::Succes);
        QVERIFY(UtilisateurDao().trouverParCourriel("mtraore@lag.com").has_value());
    }

    void inscrire_courrielDoublonCasse_refuse()
    {
        AuthControleur auth;
        QCOMPARE(auth.inscrire("Sylla", "A", " ASylla@LAG.com ", "x"), ResultatInscription::CourrielDejaUtilise);
    }

    void inscrire_champVide_refuse()
    {
        AuthControleur auth;
        QCOMPARE(auth.inscrire("", "Moussa", "m@lag.com", "x"), ResultatInscription::ChampsManquants);
        QCOMPARE(auth.inscrire("Traore", "Moussa", "m@lag.com", ""), ResultatInscription::ChampsManquants);
    }

    void inscrire_sansArobase()
    {
        AuthControleur auth;
        QCOMPARE(auth.inscrire("Traore", "Moussa", "mtraore.lag.com", "x"), ResultatInscription::CourrielInvalide);
    }

    void listerDemandes_admin()
    {
        sessionComme("admin@lag.com");
        const auto demandes = UtilisateurControleur().listerDemandes();
        QCOMPARE(demandes.size(), 1);
        QCOMPARE(demandes.first().courriel, QString("kndiaye@lag.com"));
        QVERIFY(demandes.first().enAttente);
    }

    void accepter_puisConnexion()
    {
        sessionComme("admin@lag.com");
        QVERIFY(UtilisateurControleur().accepter(idDe("kndiaye@lag.com"), Role::Employe));
        Session::instance().fermer();

        AuthControleur auth;
        QCOMPARE(auth.connecter("kndiaye@lag.com", "Demo123!"), ResultatConnexion::Succes);
        QCOMPARE(Session::instance().utilisateur().role, Role::Employe);
    }

    void accepter_administrateur_refuse()
    {
        sessionComme("admin@lag.com");
        QVERIFY(!UtilisateurControleur().accepter(idDe("kndiaye@lag.com"), Role::Administrateur));
    }

    void refuser_supprime()
    {
        sessionComme("admin@lag.com");
        UtilisateurControleur uc;
        QVERIFY(uc.refuser(idDe("kndiaye@lag.com")));
        QVERIFY(uc.listerDemandes().isEmpty());
        QVERIFY(!UtilisateurDao().trouverParCourriel("kndiaye@lag.com").has_value());
    }

    void refuser_compteActif_impossible()
    {
        sessionComme("admin@lag.com");
        QVERIFY(!UtilisateurControleur().refuser(idDe("asylla@lag.com")));
        QVERIFY(UtilisateurDao().trouverParCourriel("asylla@lag.com").has_value());
    }

    void nonAdmin_neVoitPasDemandes()
    {
        sessionComme("asylla@lag.com");
        UtilisateurControleur uc;
        QVERIFY(uc.listerDemandes().isEmpty());
        QVERIFY(!uc.accepter(idDe("kndiaye@lag.com"), Role::Employe));
    }

    void listerEmployesActifs_exclutDemandes()
    {
        QStringList courriels;
        for (const Utilisateur& u : UtilisateurDao().listerEmployesActifs()) courriels << u.courriel;
        QVERIFY(courriels.contains("asylla@lag.com"));
        QVERIFY(courriels.contains("fdiop@lag.com"));
        QVERIFY(!courriels.contains("kndiaye@lag.com"));     // demande en attente
        QVERIFY(!courriels.contains("abenbrahim@lag.com"));  // inactif
        QVERIFY(!courriels.contains("bdiasse@lag.com"));     // gestionnaire
    }

    void connexion_compteDesactive_echec()
    {
        AuthControleur auth;
        QCOMPARE(auth.connecter("abenbrahim@lag.com", "Demo123!"), ResultatConnexion::Echec);
    }
};

QTEST_GUILESS_MAIN(TestInscription)
#include "test_inscription.moc"
