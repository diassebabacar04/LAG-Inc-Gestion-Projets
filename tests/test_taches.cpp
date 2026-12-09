// Tests tâches, sous-tâches, assignation et droits du Kanban (backend Aziz, sprint 4).
#include "BdTest.h"
#include "controleur/Session.h"
#include "controleur/TacheControleur.h"
#include "dao/TacheDao.h"
#include "dao/UtilisateurDao.h"

static void sessionComme(const QString& courriel)
{
    Session::instance().ouvrir(*UtilisateurDao().trouverParCourriel(courriel));
}

static Tache nouvelleTache(int idProjet, int idParent, const QString& titre, double heures = 5)
{
    Tache t;
    t.idProjet = idProjet;
    t.idParent = idParent;
    t.titre = titre;
    t.heuresEstimees = heures;
    return t;
}

// Fabrique des objets en mémoire pour tester la règle pure peutDeplacer.
static Utilisateur personne(int id, Role role) { Utilisateur u; u.id = id; u.role = role; return u; }
static Projet projetDe(int idGestionnaire) { Projet p; p.id = 1; p.idGestionnaire = idGestionnaire; return p; }
static Tache tacheDe(int idAssigne, StatutTache s = StatutTache::EnCours) { Tache t; t.id = 1; t.idAssigne = idAssigne; t.statut = s; return t; }

class TestTaches : public QObject {
    Q_OBJECT
private slots:
    void init()
    {
        QVERIFY(BdTest::preparer());
        Session::instance().fermer();
    }

    // ---- Statuts ----
    void statuts_cinqColonnesDansLOrdre()
    {
        QCOMPARE(Statut::tous().size(), 5);
        QCOMPARE(Statut::tous().first(), StatutTache::AFaire);
        QCOMPARE(Statut::tous().last(), StatutTache::Terminee);
        QCOMPARE(Statut::texte(StatutTache::EnRevue), QString("En revue"));
        QCOMPARE(Statut::versBd(StatutTache::Prete), QString("Prete"));
        QCOMPARE(Statut::depuisBd("Terminee"), StatutTache::Terminee);
    }

    // ---- Création ----
    void creerTache_commenceAFaire()
    {
        sessionComme("bdiasse@lag.com");
        TacheControleur tc;
        Tache t = nouvelleTache(1, 0, "Déploiement");
        QCOMPARE(tc.creer(t), ResultatTache::Succes);
        QVERIFY(t.id > 0);
        const auto lue = TacheDao().trouver(t.id);
        QCOMPARE(lue->statut, StatutTache::AFaire);
        QCOMPARE(lue->idParent, 0);
    }

    void creerSousTache_parentDuMemeProjet()
    {
        sessionComme("bdiasse@lag.com");
        TacheControleur tc;
        Tache sous = nouvelleTache(1, 6, "Écran Kanban");
        QCOMPARE(tc.creer(sous), ResultatTache::Succes);
        QCOMPARE(TacheControleur::numeros(tc.lister(1)).value(sous.id), QString("2.1.1"));

        Tache autreProjet = nouvelleTache(1, 9, "Mauvais parent");   // 9 = tâche de PRJ-002
        QCOMPARE(tc.creer(autreProjet), ResultatTache::ParentInvalide);
    }

    void creerTache_titreVide_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Tache t = nouvelleTache(1, 0, "   ");
        QCOMPARE(TacheControleur().creer(t), ResultatTache::TitreManquant);
    }

    void creerTache_heuresNegatives_refuse()
    {
        sessionComme("bdiasse@lag.com");
        Tache t = nouvelleTache(1, 0, "Tâche", -1);
        QCOMPARE(TacheControleur().creer(t), ResultatTache::HeuresInvalides);
    }

    void creerTache_gestionnaireNonResponsable_refuse()
    {
        sessionComme("blo@lag.com");
        Tache t = nouvelleTache(1, 0, "Tâche");
        QCOMPARE(TacheControleur().creer(t), ResultatTache::NonAutorise);
        sessionComme("asylla@lag.com");
        QCOMPARE(TacheControleur().creer(t), ResultatTache::NonAutorise);
    }

    // ---- Assignation ----
    void assigner_deuxFois_garde_dernier()
    {
        sessionComme("bdiasse@lag.com");
        TacheControleur tc;
        const int idSylla = UtilisateurDao().trouverParCourriel("asylla@lag.com")->id;
        const int idDiop = UtilisateurDao().trouverParCourriel("fdiop@lag.com")->id;
        QCOMPARE(tc.assigner(8, idSylla), ResultatTache::Succes);
        QCOMPARE(tc.assigner(8, idDiop), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(8)->idAssigne, idDiop);
        QCOMPARE(TacheDao().trouver(8)->nomAssigne, QString("F. Diop"));
        QCOMPARE(BdTest::compter("SELECT COUNT(*) FROM affectation WHERE id_tache = 8"), 1);
    }

    void assigner_demandeEnAttente_refuse()
    {
        sessionComme("bdiasse@lag.com");
        const int idKarim = UtilisateurDao().trouverParCourriel("kndiaye@lag.com")->id;
        QCOMPARE(TacheControleur().assigner(8, idKarim), ResultatTache::EmployeInvalide);
    }

    void assigner_nonResponsable_refuse()
    {
        sessionComme("blo@lag.com");
        const int idSylla = UtilisateurDao().trouverParCourriel("asylla@lag.com")->id;
        QCOMPARE(TacheControleur().assigner(8, idSylla), ResultatTache::NonAutorise);
    }

    // ---- Règle du Kanban (pure) ----
    void peutDeplacer_gestionnaire_tout()
    {
        const Utilisateur g = personne(2, Role::Gestionnaire);
        QVERIFY(TacheControleur::peutDeplacer(g, projetDe(2), tacheDe(4), StatutTache::Terminee));
        QVERIFY(TacheControleur::peutDeplacer(g, projetDe(2), tacheDe(4, StatutTache::Terminee), StatutTache::EnCours));
        QVERIFY(!TacheControleur::peutDeplacer(g, projetDe(3), tacheDe(4), StatutTache::EnCours));   // pas son projet
    }

    void peutDeplacer_employe_saTache_jusquaRevue()
    {
        const Utilisateur e = personne(4, Role::Employe);
        QVERIFY(TacheControleur::peutDeplacer(e, projetDe(2), tacheDe(4), StatutTache::EnRevue));
        QVERIFY(!TacheControleur::peutDeplacer(e, projetDe(2), tacheDe(4), StatutTache::Terminee));
        QVERIFY(!TacheControleur::peutDeplacer(e, projetDe(2), tacheDe(4, StatutTache::Terminee), StatutTache::EnRevue));
    }

    void peutDeplacer_employe_tacheAutre_refuse()
    {
        const Utilisateur e = personne(4, Role::Employe);
        QVERIFY(!TacheControleur::peutDeplacer(e, projetDe(2), tacheDe(6), StatutTache::EnCours));
        QVERIFY(!TacheControleur::peutDeplacer(e, projetDe(2), tacheDe(0), StatutTache::EnCours));   // non assignée
    }

    void peutDeplacer_administrateur_tout()   // sprint 5 : US-15 crit 2
    {
        QVERIFY(TacheControleur::peutDeplacer(personne(1, Role::Administrateur), projetDe(2), tacheDe(4), StatutTache::Terminee));
    }

    // ---- Changement de statut en base ----
    void changerStatut_employe_saTache()
    {
        sessionComme("asylla@lag.com");
        TacheControleur tc;
        QCOMPARE(tc.changerStatut(7, StatutTache::EnCours), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(7)->statut, StatutTache::EnCours);
        QCOMPARE(tc.changerStatut(7, StatutTache::Terminee), ResultatTache::NonAutorise);
        QCOMPARE(tc.changerStatut(6, StatutTache::EnRevue), ResultatTache::NonAutorise);   // tâche de F. Diop
        QCOMPARE(TacheControleur::messageDeplacement(StatutTache::Terminee, ResultatTache::NonAutorise),
                 QString("Seul le gestionnaire du projet peut mettre une tâche dans « Terminée »."));
    }

    void changerStatut_gestionnaire_termine()
    {
        sessionComme("bdiasse@lag.com");
        QCOMPARE(TacheControleur().changerStatut(4, StatutTache::Terminee), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(4)->statut, StatutTache::Terminee);
    }

    void deplacerVersMemeStatut_estSansEffet()
    {
        sessionComme("bdiasse@lag.com");
        QCOMPARE(TacheControleur().changerStatut(8, StatutTache::AFaire), ResultatTache::Succes);
        QCOMPARE(TacheDao().trouver(8)->statut, StatutTache::AFaire);
    }

    // ---- Liste et numérotation ----
    void lister_employe_projetInvisible_vide()
    {
        sessionComme("asylla@lag.com");
        QVERIFY(TacheControleur().lister(2).isEmpty());   // PRJ-002 : aucune tâche d'A. Sylla
        QCOMPARE(TacheControleur().lister(1).size(), 8);
    }

    void numeros_arbre()
    {
        sessionComme("bdiasse@lag.com");
        const QMap<int, QString> n = TacheControleur::numeros(TacheControleur().lister(1));
        QCOMPARE(n.value(1), QString("1"));
        QCOMPARE(n.value(2), QString("1.1"));
        QCOMPARE(n.value(3), QString("1.1.1"));
        QCOMPARE(n.value(4), QString("1.2"));
        QCOMPARE(n.value(5), QString("2"));
        QCOMPARE(n.value(6), QString("2.1"));
        QCOMPARE(n.value(7), QString("2.2"));
        QCOMPARE(n.value(8), QString("3"));
    }
};

QTEST_GUILESS_MAIN(TestTaches)
#include "test_taches.moc"
