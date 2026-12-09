// Tests création et liste des projets (backend Aziz, sprint 4).
#include "BdTest.h"
#include "controleur/ProjetControleur.h"
#include "controleur/Session.h"
#include "dao/UtilisateurDao.h"

static void sessionComme(const QString& courriel)
{
    Session::instance().ouvrir(*UtilisateurDao().trouverParCourriel(courriel));
}

static Projet nouveauProjet(const QString& code)
{
    Projet p;
    p.code = code;
    p.nom = "Refonte intranet";
    p.description = "Projet de démo";
    p.heuresPrevues = 60;
    p.dateDebut = QDate(2026, 11, 24);
    p.dateFin = QDate(2027, 1, 31);
    return p;
}

static QStringList codes(const QList<Projet>& projets)
{
    QStringList c;
    for (const Projet& p : projets) c << p.code;
    return c;
}

class TestProjets : public QObject {
    Q_OBJECT
private slots:
    void init()
    {
        QVERIFY(BdTest::preparer());
        Session::instance().fermer();
    }

    void creerProjet_ok()
    {
        sessionComme("bdiasse@lag.com");
        ProjetControleur pc;
        Projet p = nouveauProjet("PRJ-004");
        QCOMPARE(pc.creer(p), ResultatProjet::Succes);
        QVERIFY(p.id > 0);

        const auto ouvert = pc.ouvrir(p.id);
        QVERIFY(ouvert.has_value());
        QCOMPARE(ouvert->code, QString("PRJ-004"));
        QCOMPARE(ouvert->idGestionnaire, Session::instance().utilisateur().id);
        QCOMPARE(ouvert->nomGestionnaire, QString("B. Diasse"));
        QCOMPARE(ouvert->statut, QString("Actif"));
        QCOMPARE(ouvert->dateFin, QDate(2027, 1, 31));
        QVERIFY(codes(pc.lister()).contains("PRJ-004"));
    }

    void creerProjet_codeDouble_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Projet p = nouveauProjet(" prj-001 ");
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::CodeDejaUtilise);
    }

    void creerProjet_heuresNegatives_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Projet p = nouveauProjet("PRJ-004");
        p.heuresPrevues = -5;
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::HeuresInvalides);
    }

    void creerProjet_finAvantDebut_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Projet p = nouveauProjet("PRJ-004");
        p.dateFin = p.dateDebut;
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::DatesInvalides);
    }

    void creerProjet_champsManquants_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Projet p = nouveauProjet("  ");
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::ChampsManquants);
    }

    void creerProjet_employe_refuse()
    {
        sessionComme("asylla@lag.com");
        Projet p = nouveauProjet("PRJ-004");
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::NonAutorise);
        sessionComme("admin@lag.com");
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::NonAutorise);
    }

    void employe_voitSeulementSesProjets()
    {
        sessionComme("asylla@lag.com");
        ProjetControleur pc;
        QCOMPARE(codes(pc.lister()), QStringList({"PRJ-001"}));
        QVERIFY(pc.ouvrir(1).has_value());
        QVERIFY(!pc.ouvrir(3).has_value());

        sessionComme("fdiop@lag.com");
        QCOMPARE(codes(ProjetControleur().lister()), QStringList({"PRJ-001", "PRJ-002"}));
    }

    void gestionnaire_voitTousLesProjets()
    {
        sessionComme("blo@lag.com");
        QCOMPARE(ProjetControleur().lister().size(), 3);
    }

    void nonConnecte_neVoitRien()
    {
        QVERIFY(ProjetControleur().lister().isEmpty());
    }

    void estResponsable_seulementSonProjet()
    {
        sessionComme("bdiasse@lag.com");
        ProjetControleur pc;
        QVERIFY(ProjetControleur::estResponsable(*pc.ouvrir(1)));
        QVERIFY(!ProjetControleur::estResponsable(*pc.ouvrir(2)));
    }
};

QTEST_GUILESS_MAIN(TestProjets)
#include "test_projets.moc"
