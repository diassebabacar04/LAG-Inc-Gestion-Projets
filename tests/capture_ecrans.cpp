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
    f.ouvrirProjet(1);
    capturer(&f, "7_kanban_employe");
    return 0;
}
