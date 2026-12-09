// Tests du sprint 5 : un test par critère important des user stories restantes (Bamba).
#include "BdTest.h"
#include "controleur/ApprobationControleur.h"
#include "controleur/AuthControleur.h"
#include "controleur/GabaritControleur.h"
#include "controleur/ProjetControleur.h"
#include "controleur/Session.h"
#include "controleur/SuiviControleur.h"
#include "controleur/TacheControleur.h"
#include "controleur/TempsControleur.h"
#include "controleur/UtilisateurControleur.h"
#include "dao/GabaritDao.h"
#include "dao/ProjetDao.h"
#include "dao/TacheDao.h"
#include "dao/TempsDao.h"
#include "dao/UtilisateurDao.h"

static void sessionComme(const QString& courriel)
{
    Session::instance().ouvrir(*UtilisateurDao().trouverParCourriel(courriel));
}

static const LigneSuivi* ligne(const QList<LigneSuivi>& lignes, const QString& debutNom)
{
    for (const LigneSuivi& l : lignes) if (l.nom.startsWith(debutNom)) return &l;
    return nullptr;
}

class TestSprint5 : public QObject {
    Q_OBJECT
private slots:
    void init()
    {
        QVERIFY(BdTest::preparer());
        Session::instance().fermer();
    }

    // ---- Comptes (US-03, US-05) ----
    void us05_modifierEtDesactiver()
    {
        sessionComme("admin@lag.com");
        UtilisateurControleur uc;
        const int idDiop = UtilisateurDao().trouverParCourriel("fdiop@lag.com")->id;
        QCOMPARE(uc.modifier(idDiop, "Diop", "Fatou", "asylla@lag.com", Role::Employe), ResultatCompte::CourrielDejaUtilise);
        QCOMPARE(uc.modifier(idDiop, "Diop", "Fatou", "fdiop@lag.com", Role::Gestionnaire), ResultatCompte::Succes);
        QCOMPARE(UtilisateurDao().trouverParCourriel("fdiop@lag.com")->role, Role::Gestionnaire);
        QVERIFY(uc.desactiver(idDiop));
        QCOMPARE(AuthControleur().connecter("fdiop@lag.com", "Demo123!"), ResultatConnexion::Echec);   // US-01 crit 1
    }

    void us03_changerMotDePasse()
    {
        sessionComme("asylla@lag.com");
        AuthControleur ac;
        QCOMPARE(ac.changerMotDePasse("mauvais", "Nouveau1!", "Nouveau1!"), ResultatMotDePasse::AncienIncorrect);
        QCOMPARE(ac.changerMotDePasse("Demo123!", "Nouveau1!", "Autre12!"), ResultatMotDePasse::ConfirmationDifferente);
        QCOMPARE(ac.changerMotDePasse("Demo123!", "faible", "faible"), ResultatMotDePasse::TropFaible);
        QCOMPARE(ac.changerMotDePasse("Demo123!", "Nouveau1!", "Nouveau1!"), ResultatMotDePasse::Succes);
        QCOMPARE(AuthControleur().connecter("asylla@lag.com", "Nouveau1!"), ResultatConnexion::Succes);
    }

    // ---- Projets (US-09, US-11) ----
    void us09_statut_seulementResponsable()
    {
        sessionComme("blo@lag.com");
        QCOMPARE(ProjetControleur().changerStatut(1, "EnAttente"), ResultatProjet::NonAutorise);
        sessionComme("bdiasse@lag.com");
        QCOMPARE(ProjetControleur().changerStatut(1, "EnAttente"), ResultatProjet::Succes);
        QCOMPARE(ProjetDao().trouver(1)->statut, QString("EnAttente"));
    }

    void us11_projetActif_nonSupprime()
    {
        sessionComme("bdiasse@lag.com");
        QCOMPARE(ProjetControleur().supprimer(1), ResultatProjet::ProjetActif);
        sessionComme("blo@lag.com");
        QCOMPARE(ProjetControleur().supprimer(2), ResultatProjet::Succes);   // En attente
        QVERIFY(!ProjetDao().trouver(2));
    }

    // ---- Tâches (US-14, US-16, US-17) ----
    void us14_modifierEtSupprimerAvecSousTaches()
    {
        sessionComme("bdiasse@lag.com");
        TacheControleur tc;
        QCOMPARE(tc.modifier(8, "Tests finaux", "", 25), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(8)->heuresEstimees, 25.0);
        QCOMPARE(tc.supprimer(5), ResultatTache::Succes);   // Développement + Interface + Logique
        QVERIFY(!TacheDao().trouver(6));
        QVERIFY(!TacheDao().trouver(7));
    }

    void us16_listeSansAssigneEtRetrait()
    {
        sessionComme("bdiasse@lag.com");
        TacheControleur tc;
        for (const Utilisateur& u : tc.employesAssignables(4)) QVERIFY(u.courriel != "asylla@lag.com");
        QCOMPARE(tc.retirerAssignation(7), ResultatTache::Succes);
        sessionComme("asylla@lag.com");
        QCOMPARE(TempsControleur().saisir(QDate(2026, 11, 30), 7, 2), ResultatTemps::TacheFermee);   // crit 3
        QVERIFY(TempsDao().heuresParTache().value(7) > 0);                                           // heures gardées
    }

    void us17_mesTaches_seulementLesMiennes()
    {
        sessionComme("asylla@lag.com");
        const QList<Tache> miennes = TacheControleur().mesTaches();
        QCOMPARE(miennes.size(), 4);   // tâches 2, 3, 4, 7
        for (const Tache& t : miennes) QCOMPARE(t.codeProjet, QString("PRJ-001"));
    }

    // ---- Gabarits (US-18, US-19) ----
    void us18_enregistrerPuisCreer()
    {
        sessionComme("bdiasse@lag.com");
        GabaritControleur gc;
        QCOMPARE(gc.enregistrerProjet(1, "Projet Web standard"), ResultatGabarit::NomDejaUtilise);
        QCOMPARE(gc.enregistrerProjet(1, "Gabarit Site Web"), ResultatGabarit::Succes);
        QCOMPARE(gc.lister().size(), 2);

        Projet p;
        p.code = "PRJ-010"; p.nom = "Nouveau site"; p.heuresPrevues = 60;
        p.dateDebut = QDate(2026, 12, 1); p.dateFin = QDate(2027, 2, 1);
        QCOMPARE(gc.creerProjet(1, p), ResultatProjet::Succes);
        const QList<Tache> taches = TacheDao().listerParProjet(p.id);
        QCOMPARE(taches.size(), 6);
        QCOMPARE(taches[1].idParent, taches[0].id);              // Maquettes sous Analyse
        QCOMPARE(gc.apercu(1).size(), 6);                         // gabarit d'origine inchangé
    }

    void us19_doubleConfirmation()
    {
        sessionComme("bdiasse@lag.com");
        GabaritControleur gc;
        Projet p;
        p.code = "PRJ-011"; p.nom = "Depuis gabarit"; p.heuresPrevues = 10;
        p.dateDebut = QDate(2026, 12, 1); p.dateFin = QDate(2027, 1, 1);
        QCOMPARE(gc.creerProjet(1, p), ResultatProjet::Succes);
        QCOMPARE(gc.supprimer(1, "projet web"), ResultatGabarit::NomDifferent);
        QCOMPARE(gc.supprimer(1, "Projet Web standard"), ResultatGabarit::Succes);
        QVERIFY(ProjetDao().trouver(p.id));                        // le projet créé reste
        QCOMPARE(TacheDao().listerParProjet(p.id).size(), 6);
    }

    // ---- Saisie des heures (US-20 à US-23) ----
    void us20_reglesDeSaisie()
    {
        sessionComme("asylla@lag.com");
        TempsControleur tc;
        const QDate aujourdhui = QDate::currentDate();
        QCOMPARE(tc.saisir(aujourdhui.addDays(1), 7, 2), ResultatTemps::DateFuture);
        QCOMPARE(tc.saisir(aujourdhui, 6, 2), ResultatTemps::TacheFermee);    // tâche de F. Diop
        QCOMPARE(tc.saisir(aujourdhui, 7, 25), ResultatTemps::HeuresInvalides);
        QCOMPARE(tc.saisir(aujourdhui, 7, 2, QString(201, 'x')), ResultatTemps::CommentaireTropLong);
        QCOMPARE(tc.saisir(aujourdhui, 7, 2, "Revue du code"), ResultatTemps::Succes);
        for (const Tache& t : tc.tachesSaisissables()) QVERIFY(t.statut != StatutTache::Terminee);
    }

    void us21_tacheTerminee_plusDeSaisie()
    {
        sessionComme("asylla@lag.com");
        QCOMPARE(TempsControleur().saisir(QDate(2026, 11, 30), 2, 1), ResultatTemps::TacheFermee);   // Maquettes : terminée
    }

    void us22_grilleEtTotaux()
    {
        sessionComme("asylla@lag.com");
        TempsControleur tc;
        const FeuilleTemps f = tc.feuille(QDate(2026, 11, 25));
        QCOMPARE(f.statut, QString("Soumise"));
        QCOMPARE(f.total, 21.0);
        const QList<LigneFeuille> lignes = tc.lignes(f);
        QCOMPARE(TempsControleur::totauxParJour(lignes).value(QDate(2026, 11, 25)), 6.0);
        for (const LigneFeuille& l : lignes) QVERIFY(!l.modifiable);   // soumise = verrouillée
        sessionComme("fdiop@lag.com");   // feuille rejetée : heures lundi et mardi seulement
        const FeuilleTemps rejetee = tc.feuille(QDate(2026, 11, 16));
        QCOMPARE(TempsControleur::joursSansHeure(rejetee.debutSemaine, TempsControleur::lignesDesSaisies(rejetee),
                                                 QDate(2026, 12, 1)),
                 (QList<QDate>{ QDate(2026, 11, 18), QDate(2026, 11, 19), QDate(2026, 11, 20) }));
    }

    void us23_modifiableAvantApprobation()
    {
        sessionComme("asylla@lag.com");
        TempsControleur tc;
        QCOMPARE(tc.saisir(QDate(2026, 11, 19), 4, 1), ResultatTemps::FeuilleVerrouillee);   // approuvée
        QCOMPARE(tc.saisir(QDate(2026, 11, 30), 7, 0), ResultatTemps::Succes);               // effacer
        QCOMPARE(tc.feuille(QDate(2026, 11, 30)).total, 2.0);
        QCOMPARE(tc.soumettre(QDate(2026, 11, 9)), ResultatTemps::FeuilleVide);              // rien saisi
        QCOMPARE(tc.soumettre(QDate(2026, 11, 30)), ResultatTemps::Succes);
        QCOMPARE(tc.saisir(QDate(2026, 11, 30), 7, 3), ResultatTemps::FeuilleVerrouillee);   // soumise
    }

    // ---- Approbation (US-24, US-25) ----
    void us24_approuver()
    {
        sessionComme("bdiasse@lag.com");
        ApprobationControleur ac;
        QCOMPARE(ac.aReviser().size(), 2);                 // feuilles 2 et 3 (PRJ-001)
        QVERIFY(!ac.detail(2).isEmpty());
        QCOMPARE(ac.approuver(2), ResultatApprobation::Succes);
        const FeuilleTemps f = *TempsDao().trouverParId(2);
        QCOMPARE(f.statut, QString("Approuvee"));
        QCOMPARE(f.nomValidateur, QString("B. Diasse"));
        QVERIFY(f.dateDecision.isValid());
        sessionComme("blo@lag.com");
        QCOMPARE(ApprobationControleur().aReviser().size(), 1);   // feuille 3 (tâche 9 sur PRJ-002)
        QCOMPARE(ApprobationControleur().approuver(1), ResultatApprobation::NonAutorise);
    }

    void us25_rejeterAvecCommentaire()
    {
        sessionComme("bdiasse@lag.com");
        ApprobationControleur ac;
        QCOMPARE(ac.rejeter(3, "  "), ResultatApprobation::CommentaireManquant);
        QCOMPARE(ac.rejeter(3, "Vendredi : 9 h sur Tests ?"), ResultatApprobation::Succes);
        sessionComme("fdiop@lag.com");
        TempsControleur tc;
        const FeuilleTemps f = tc.feuille(QDate(2026, 11, 23));
        QCOMPARE(f.statut, QString("Rejetee"));
        QCOMPARE(f.commentaireRejet, QString("Vendredi : 9 h sur Tests ?"));
        QCOMPARE(tc.saisir(QDate(2026, 11, 27), 8, 7), ResultatTemps::Succes);   // redevient modifiable
        QCOMPARE(tc.soumettre(QDate(2026, 11, 27)), ResultatTemps::Succes);
    }

    // ---- Suivi (US-26, US-27, US-28, US-29) ----
    void us26_tableauDeBord()
    {
        sessionComme("bdiasse@lag.com");
        const QList<LigneSuivi> lignes = SuiviControleur().tableau();
        const LigneSuivi* projet = ligne(lignes, "Site Web client");
        QVERIFY(projet && projet->estProjet);
        QCOMPARE(projet->reelles, 107.0);
        QCOMPARE(projet->pourcentage(), 89);
        QCOMPARE(ligne(lignes, "1.2 Base de données")->alerte, LigneSuivi::Alerte::Rouge);
        QCOMPARE(ligne(lignes, "3 Tests")->alerte, LigneSuivi::Alerte::Orange);
        QCOMPARE(ligne(lignes, "2 Développement")->reelles, 63.0);   // somme des sous-tâches
        QVERIFY(!ligne(lignes, "Application mobile"));                // projet de B. Lô
    }

    void us27_pourcentageTerminees()
    {
        sessionComme("bdiasse@lag.com");
        QCOMPARE(TacheControleur::pourcentageTerminees(TacheControleur().lister(1)), 38);   // 3 sur 8
    }

    void us28_csvMemesColonnes()
    {
        sessionComme("bdiasse@lag.com");
        const QString csv = SuiviControleur::versCsv(SuiviControleur().tableau());
        QVERIFY(csv.startsWith("Projet;Tâche;Heures estimées;Heures réelles;Écart;% consommé\n"));
        QVERIFY(csv.contains("PRJ-001;1.2 Base de données;15,0;20,0;5,0;133"));
    }

    void us29_totauxEmploye()
    {
        sessionComme("asylla@lag.com");
        TempsControleur tc;
        QCOMPARE(tc.totalSemaine(QDate(2026, 11, 25)), 21.0);
        QCOMPARE(tc.totalMois(QDate(2026, 11, 10)), 48.0);
        QCOMPARE(tc.repartitionMois(QDate(2026, 11, 10)).value("PRJ-001"), 48.0);
        QCOMPARE(tc.totalMois(QDate(2026, 12, 1)), 2.0);
    }
};

QTEST_GUILESS_MAIN(TestSprint5)
#include "test_sprint5.moc"
