#include "FenetreConnexion.h"
#include "AuthControleur.h"
#include "FenetreCreationCompte.h"
#include <QMessageBox>

FenetreConnexion::FenetreConnexion(QWidget* parent)
    : QDialog(parent)
{
    ui.setupUi(this);

    connect(ui.boutonConnexion, &QPushButton::clicked,
        this, &FenetreConnexion::onConnexionClique);
    connect(ui.boutonCreerCompte, &QPushButton::clicked,
        this, &FenetreConnexion::onCreerCompteClique);
    connect(ui.champCourriel, &QLineEdit::textChanged,
        this, &FenetreConnexion::effacerErreur);
    connect(ui.champMotDePasse, &QLineEdit::textChanged,
        this, &FenetreConnexion::effacerErreur);
}

FenetreConnexion::~FenetreConnexion()
{
}

void FenetreConnexion::onConnexionClique()
{
    QString messageErreur;

    // MODIFIÉ : toute la vérification est faite par le contrôleur
    bool reussi = AuthControleur::connecter(ui.champCourriel->text(),
        ui.champMotDePasse->text(),
        utilisateurConnecte,
        messageErreur);
    if (reussi) {
        accept();   // ferme la fenêtre en signalant « connexion réussie »
    }
    else {
        afficherErreur(messageErreur);
        ui.champMotDePasse->clear();      // on efface le mot de passe par sécurité
        ui.champMotDePasse->setFocus();   // et on replace le curseur dedans
    }
}

void FenetreConnexion::onCreerCompteClique()
{
    FenetreCreationCompte fenetre(this);
    if (fenetre.exec() == QDialog::Accepted) {
        // Compte créé : on pré-remplit son courriel pour la connexion
        ui.champCourriel->setText(fenetre.getCourrielCree());
        ui.champMotDePasse->setFocus();
    }
}

void FenetreConnexion::afficherErreur(const QString& message)
{
    ui.labelErreur->setText(message);
}

void FenetreConnexion::effacerErreur()
{
    ui.labelErreur->clear();
}