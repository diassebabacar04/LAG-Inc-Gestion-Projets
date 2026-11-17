#pragma once
#include <QtWidgets/QDialog>
#include "ui_FenetreCreationCompte.h"

// VUE : formulaire de création de compte
class FenetreCreationCompte : public QDialog
{
    Q_OBJECT

public:
    FenetreCreationCompte(QWidget* parent = nullptr);
    ~FenetreCreationCompte();

    // Courriel du compte créé, pour le pré-remplir dans l'écran de connexion
    QString getCourrielCree() const { return courrielCree; }

private slots:
    void onDemanderValidationClique();
    void effacerErreur();

private:
    Ui::FenetreCreationCompteClass ui;
    QString courrielCree;
};