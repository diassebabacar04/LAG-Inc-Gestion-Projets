// Point d'entrée (Bamba).
#include <QApplication>
#include <QMessageBox>
#include "commun/BaseDeDonnees.h"
#include "vue/FenetrePrincipale.h"
#include "vue/StyleGitHub.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("LAG Inc.");
    app.setStyle("Fusion");
    app.setStyleSheet(STYLE_APP);

    if (!BaseDeDonnees::ouvrir()) {
        QMessageBox::critical(nullptr, "LAG Inc.",
            "Impossible de joindre la base de données.\n\n"
            "Vérifiez config.ini à côté de lag_app.exe.\n\n" + BaseDeDonnees::derniereErreur());
        return 1;
    }

    FenetrePrincipale fenetre;
    fenetre.show();
    return app.exec();
}
