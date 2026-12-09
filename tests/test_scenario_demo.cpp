// Scénario de la démo du sprint 4, de bout en bout, par les contrôleurs (Bamba).
#include "BdTest.h"
#include "controleur/AuthControleur.h"
#include "controleur/ProjetControleur.h"
#include "controleur/Session.h"
#include "controleur/TacheControleur.h"
#include "controleur/UtilisateurControleur.h"
#include "dao/TacheDao.h"
#include "dao/UtilisateurDao.h"

class TestScenarioDemo : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() { QVERIFY(BdTest::preparer()); }

    void scenarioComplet()
    {
        AuthControleur auth;

        // 1. Moussa s'inscrit : son compte attend l'administrateur.
        QCOMPARE(auth.inscrire("Traore", "Moussa", "mtraore@lag.com", "Moussa2026!"), ResultatInscription::Succes);
        QCOMPARE(auth.connecter("mtraore@lag.com", "Moussa2026!"), ResultatConnexion::EnAttente);

        // 2. L'admin accepte Moussa comme Employé.
        QCOMPARE(auth.connecter("admin@lag.com", "Demo123!"), ResultatConnexion::Succes);
        const int idMoussa = UtilisateurDao().trouverParCourriel("mtraore@lag.com")->id;
        QVERIFY(UtilisateurControleur().accepter(idMoussa, Role::Employe));
        auth.deconnecter();

        // 3. B. Diasse crée PRJ-004, une tâche, une sous-tâche, et assigne la sous-tâche à Moussa.
        QCOMPARE(auth.connecter("bdiasse@lag.com", "Demo123!"), ResultatConnexion::Succes);
        Projet p;
        p.code = "PRJ-004"; p.nom = "Refonte intranet"; p.heuresPrevues = 60;
        p.dateDebut = QDate(2026, 11, 24); p.dateFin = QDate(2027, 2, 28);
        QCOMPARE(ProjetControleur().creer(p), ResultatProjet::Succes);

        TacheControleur tc;
        Tache conception; conception.idProjet = p.id; conception.titre = "Conception"; conception.heuresEstimees = 10;
        QCOMPARE(tc.creer(conception), ResultatTache::Succes);
        Tache maquettes; maquettes.idProjet = p.id; maquettes.idParent = conception.id;
        maquettes.titre = "Maquettes"; maquettes.heuresEstimees = 4;
        QCOMPARE(tc.creer(maquettes), ResultatTache::Succes);
        QCOMPARE(tc.assigner(maquettes.id, idMoussa), ResultatTache::Succes);

        const QMap<int, QString> n = TacheControleur::numeros(tc.lister(p.id));
        QCOMPARE(n.value(conception.id), QString("1"));
        QCOMPARE(n.value(maquettes.id), QString("1.1"));
        auth.deconnecter();

        // 4. Moussa ouvre son projet et glisse sa carte jusqu'à « En revue », pas plus loin.
        QCOMPARE(auth.connecter("mtraore@lag.com", "Moussa2026!"), ResultatConnexion::Succes);
        const QList<Projet> projets = ProjetControleur().lister();
        QCOMPARE(projets.size(), 1);
        QCOMPARE(projets.first().code, QString("PRJ-004"));
        QCOMPARE(tc.changerStatut(maquettes.id, StatutTache::EnCours), ResultatTache::Succes);
        QCOMPARE(tc.changerStatut(maquettes.id, StatutTache::EnRevue), ResultatTache::Succes);
        QCOMPARE(tc.changerStatut(maquettes.id, StatutTache::Terminee), ResultatTache::NonAutorise);
        QCOMPARE(tc.changerStatut(conception.id, StatutTache::EnCours), ResultatTache::NonAutorise);   // pas sa tâche
        auth.deconnecter();

        // 5. Le gestionnaire valide : la carte passe dans « Terminée ».
        QCOMPARE(auth.connecter("bdiasse@lag.com", "Demo123!"), ResultatConnexion::Succes);
        QCOMPARE(tc.changerStatut(maquettes.id, StatutTache::Terminee), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(maquettes.id)->statut, StatutTache::Terminee);
        auth.deconnecter();
    }
};

QTEST_GUILESS_MAIN(TestScenarioDemo)
#include "test_scenario_demo.moc"
