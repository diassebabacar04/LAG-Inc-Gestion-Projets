// Outil (Bamba) : ouvre chaque écran sur la base de test et l'enregistre en PNG dans captures/.
// Lancer avec QT_QPA_PLATFORM=offscreen sur une machine sans écran.
#include <QApplication>
#include <QDir>
#include <QPushButton>
#include <QTimer>
#include "BdTest.h"
#include "controleur/AuthControleur.h"
#include "vue/Dialogues.h"
#include "vue/FenetrePrincipale.h"
#include "vue/StyleGitHub.h"

static void attendre()
{
    for (int i = 0; i < 5; ++i) QApplication::processEvents();
}

static void capturer(QWidget* w, const QString& nom)
{
    attendre();
    QDir().mkpath("captures");
    w->grab().save("captures/" + nom + ".png");
    qInfo() << "captures/" + nom + ".png";
}

static void connecter(FenetrePrincipale& f, const QString& courriel)
{
    AuthControleur().connecter(courriel, "Demo123!");
    f.apresConnexion();
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(STYLE_APP);
    if (!BdTest::preparer()) return 1;

    FenetrePrincipale f;
    f.resize(1320, 780);
    f.show();
    capturer(&f, "1_connexion");

    DialogInscription inscription;
    inscription.show();
    capturer(&inscription, "2_inscription");
    inscription.close();

    connecter(f, "admin@lag.com");
    capturer(&f, "3_utilisateurs_admin");
    f.deconnecter();

    connecter(f, "bdiasse@lag.com");
    capturer(&f, "4_projets_gestionnaire");
    f.ouvrirProjet(1);
    capturer(&f, "5_kanban_gestionnaire");
    for (QPushButton* b : f.findChildren<QPushButton*>()) if (b->text() == "Liste") b->click();
    capturer(&f, "6_liste_gestionnaire");
    f.deconnecter();

    connecter(f, "asylla@lag.com");
    capturer(&f, "8_mes_taches_employe");          // accueil de l'employé (sprint 5)
    f.ouvrirProjet(1);
    capturer(&f, "7_kanban_employe");
    f.afficher(Ecran::FeuilleTemps);
    capturer(&f, "9_feuille_temps");
    for (QPushButton* b : f.findChildren<QPushButton*>()) if (b->toolTip() == "Semaine précédente") { b->click(); break; }
    capturer(&f, "10_feuille_soumise");
    f.deconnecter();

    connecter(f, "fdiop@lag.com");
    f.afficher(Ecran::FeuilleTemps);
    for (int i = 0; i < 2; ++i)
        for (QPushButton* b : f.findChildren<QPushButton*>()) if (b->toolTip() == "Semaine précédente") { b->click(); break; }
    capturer(&f, "11_feuille_rejetee");
    f.deconnecter();

    connecter(f, "bdiasse@lag.com");
    f.afficher(Ecran::Approbations);
    capturer(&f, "12_approbations");
    f.afficher(Ecran::TableauBord);
    capturer(&f, "13_tableau_de_bord");
    f.afficher(Ecran::Modeles);
    capturer(&f, "14_modeles");
    f.ouvrirProjet(1);
    for (QPushButton* b : f.findChildren<QPushButton*>()) if (b->text() == "Liste") b->click();
    capturer(&f, "15_detail_sprint5");
    f.deconnecter();

    connecter(f, "admin@lag.com");
    capturer(&f, "16_utilisateurs_sprint5");
    DialogMotDePasse mdp;
    mdp.show();
    capturer(&mdp, "17_mot_de_passe");
    return 0;
}
