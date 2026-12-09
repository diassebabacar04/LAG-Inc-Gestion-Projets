// Tests du Routeur (backend, sprint 3). Pas besoin de base de données.
#include <QtTest>
#include "../src/controleur/Routeur.h"

class TestRouteur : public QObject {
    Q_OBJECT
private slots:
    void accueilSelonLeRole()
    {
        QCOMPARE(Routeur::ecranAccueil(Role::Administrateur), Ecran::Utilisateurs);
        QCOMPARE(Routeur::ecranAccueil(Role::Gestionnaire),   Ecran::Projets);
        QCOMPARE(Routeur::ecranAccueil(Role::Employe),        Ecran::MesTaches);   // sprint 5 (US-29)
    }

    void employeLimiteASesEcrans()
    {
        QVERIFY(Routeur::peutAcceder(Role::Employe, Ecran::FeuilleTemps));
        QVERIFY(!Routeur::peutAcceder(Role::Employe, Ecran::Approbations));
        QVERIFY(!Routeur::peutAcceder(Role::Employe, Ecran::Utilisateurs));
    }

    void employeOuvreProjetsEtKanban()   // sprint 4
    {
        QVERIFY(Routeur::peutAcceder(Role::Employe, Ecran::Projets));
        QVERIFY(Routeur::peutAcceder(Role::Employe, Ecran::DetailProjet));
        QVERIFY(Routeur::peutAcceder(Role::Employe, Ecran::Kanban));
        QVERIFY(Routeur::menu(Role::Employe).contains(Ecran::Projets));
    }

    void seulAdminGereLesUtilisateurs()
    {
        QVERIFY(Routeur::peutAcceder(Role::Administrateur, Ecran::Utilisateurs));
        QVERIFY(!Routeur::peutAcceder(Role::Gestionnaire, Ecran::Utilisateurs));
    }

    void seulGestionnaireApprouve()
    {
        QVERIFY(Routeur::peutAcceder(Role::Gestionnaire, Ecran::Approbations));
        QVERIFY(!Routeur::peutAcceder(Role::Administrateur, Ecran::Approbations));
    }

    void connexionToujoursPermise()
    {
        QVERIFY(Routeur::peutAcceder(Role::Employe, Ecran::Connexion));
        QVERIFY(Routeur::peutAccederMaintenant(Ecran::Connexion));
        QVERIFY(!Routeur::peutAccederMaintenant(Ecran::Projets));   // personne n'est connecté
    }

    void menuDansLOrdreDesMockups()
    {
        const QList<Ecran> attendu = { Ecran::Projets, Ecran::Modeles,
                                       Ecran::Approbations, Ecran::TableauBord };
        QCOMPARE(Routeur::menu(Role::Gestionnaire), attendu);
        QVERIFY(!Routeur::menu(Role::Gestionnaire).contains(Ecran::DetailProjet));
    }

    void titresDesMockups()
    {
        QCOMPARE(Routeur::titre(Ecran::FeuilleTemps), QString("Feuille de temps"));
        QCOMPARE(Routeur::titreFenetre(Ecran::Projets), QString("LAG Inc. — Projets"));
    }
};

QTEST_APPLESS_MAIN(TestRouteur)
#include "test_routeur.moc"
