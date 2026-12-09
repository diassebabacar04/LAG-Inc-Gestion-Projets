#include "FenetreCreationCompte.h"
#include "AuthControleur.h"
#include <QMessageBox>

FenetreCreationCompte::FenetreCreationCompte(QWidget* parent)
    : QDialog(parent)
{
    ui.setupUi(this);

    // Remplir la liste des rôles : texte affiché + numéro du rôle dans la base
    ui.comboRole->addItem("Employé", 3);
    ui.comboRole->addItem("Gestionnaire de projet", 2);
    // (Administrateur n'est volontairement PAS proposé)

    connect(ui.boutonDemanderValidation, &QPushButton::clicked,
        this, &FenetreCreationCompte::onDemanderValidationClique);

    // « Déjà un compte ? Se connecter » : ferme cette fenêtre sans rien créer
    connect(ui.boutonSeConnecter, &QPushButton::clicked,
        this, &QDialog::reject);

    // Effacer le message d'erreur dès qu'on retape dans un champ
    for (QLineEdit* champ : { ui.champPrenom, ui.champNom, ui.champCourriel,
                              ui.champMotDePasse, ui.champConfirmation }) {
        connect(champ, &QLineEdit::textChanged,
            this, &FenetreCreationCompte::effacerErreur);
    }
}

FenetreCreationCompte::~FenetreCreationCompte()
{
}

void FenetreCreationCompte::onDemanderValidationClique()
{
    QString messageErreur;
    int idRole = ui.comboRole->currentData().toInt();   // 3 ou 2

    // Toute la validation et l'enregistrement sont faits par le contrôleur
    bool reussi = AuthControleur::creerCompte(ui.champPrenom->text(),
        ui.champNom->text(),
        ui.champCourriel->text(),
        ui.champMotDePasse->text(),
        ui.champConfirmation->text(),
        idRole,
        messageErreur);
    if (!reussi) {
        ui.labelErreur->setText(messageErreur);
        return;
    }

    courrielCree = ui.champCourriel->text().trimmed().toLower();
    QMessageBox::information(this, "Demande envoyée",
        "Votre compte a été créé.\n"
        "Il est en attente de validation par un administrateur.");
    accept();
}

void FenetreCreationCompte::effacerErreur()
{
    ui.labelErreur->clear();
}