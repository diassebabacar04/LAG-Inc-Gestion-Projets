#include "EcranConnexion.h"
#include "ui_EcranConnexion.h"
#include "../controleur/AuthControleur.h"   // contrat d'Aziz

EcranConnexion::EcranConnexion(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranConnexion)
{
    ui->setupUi(this);

    connect(ui->boutonConnexion, &QPushButton::clicked,
            this, &EcranConnexion::onConnexionClique);
    // Touche Entrée dans le champ « Mot de passe » = clic sur « Se connecter »
    connect(ui->champMotDePasse, &QLineEdit::returnPressed,
            this, &EcranConnexion::onConnexionClique);
    // Le message d'erreur disparaît dès que l'utilisateur retape quelque chose
    connect(ui->champCourriel, &QLineEdit::textChanged,
            this, &EcranConnexion::effacerErreur);
    connect(ui->champMotDePasse, &QLineEdit::textChanged,
            this, &EcranConnexion::effacerErreur);
}

EcranConnexion::~EcranConnexion()
{
    delete ui;
}

void EcranConnexion::onConnexionClique()
{
    QString courriel = ui->champCourriel->text().trimmed();
    QString motDePasse = ui->champMotDePasse->text();

    if (courriel.isEmpty() || motDePasse.isEmpty()) {
        ui->labelErreur->setText("Veuillez entrer votre courriel et votre mot de passe.");
        return;
    }

    // La Vue ne vérifie rien elle-même : elle demande au Contrôleur (MVC)
    AuthControleur auth;
    ResultatConnexion resultat = auth.connecter(courriel, motDePasse);

    if (resultat == ResultatConnexion::Succes) {
        ui->champMotDePasse->clear();
        emit connexionReussie();
        return;
    }

    // On vide le mot de passe AVANT d'écrire le message :
    // sinon textChanged appellerait effacerErreur et effacerait le message.
    ui->champMotDePasse->clear();
    ui->champMotDePasse->setFocus();

    if (resultat == ResultatConnexion::ErreurBD) {
        ui->labelErreur->setText("Impossible de joindre la base de données. Réessayez plus tard.");
    } else {
        // Message générique (ENF-07) : on ne dit pas si c'est le courriel ou le mot de passe
        ui->labelErreur->setText("Courriel ou mot de passe invalide.");
    }
}

void EcranConnexion::effacerErreur()
{
    ui->labelErreur->clear();
}

void EcranConnexion::reinitialiser()
{
    ui->champCourriel->clear();
    ui->champMotDePasse->clear();
    ui->labelErreur->clear();
    ui->champCourriel->setFocus();
}
