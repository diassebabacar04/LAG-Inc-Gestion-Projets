#include "FenetreConnexion.h"
#include "BaseDeDonnees.h"
#include <QtWidgets/QApplication>
#include <QMessageBox>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QString erreur;
    if (!BaseDeDonnees::ouvrir(erreur)) {
        QMessageBox::critical(nullptr, "Erreur de base de données",
            "Impossible de se connecter à MySQL :\n" + erreur);
        return 1;
    }

    // Afficher la connexion et ATTENDRE que l'utilisateur se connecte ou ferme
    FenetreConnexion fenetreConnexion;
    if (fenetreConnexion.exec() != QDialog::Accepted) {
        return 0;   // fenêtre fermée sans se connecter : on quitte
    }

    // Connexion réussie
    Utilisateur utilisateur = fenetreConnexion.getUtilisateurConnecte();

    // TEMPORAIRE : la fenêtre principale (liste des projets) sera ajoutée plus tard
    QMessageBox::information(nullptr, "Bienvenue",
        "Bonjour " + utilisateur.getPrenom() + " " + utilisateur.getNom() + " !\n"
        "Rôle n° " + QString::number(utilisateur.getIdRole()) + "\n\n"
        "La fenêtre principale sera ajoutée prochainement.");
    return 0;
}