// Point d'entrée (#47, Bamba) : ouvre la base puis la fenêtre principale.
#include <QApplication>
#include <QMessageBox>
#include "commun/BaseDeDonnees.h"
#include "vue/FenetrePrincipale.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    if (!BaseDeDonnees::ouvrir()) {
        QMessageBox::critical(nullptr, "LAG Inc.",
            "Impossible de joindre la base de données :\n" + BaseDeDonnees::derniereErreur()
            + "\n\nVérifiez config.ini à côté de lag_app.exe (voir README).");
        return 1;
    }
    FenetrePrincipale fenetre;
    fenetre.show();
    return app.exec();
}
