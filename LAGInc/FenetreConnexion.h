#pragma once

#include <QtWidgets/QDialog>
#include "ui_FenetreConnexion.h"
#include "Utilisateur.h"          // NOUVEAU

class FenetreConnexion : public QDialog
{
    Q_OBJECT

public:
    FenetreConnexion(QWidget* parent = nullptr);
    ~FenetreConnexion();

    // NOUVEAU : permet à main.cpp de savoir QUI s'est connecté
    Utilisateur getUtilisateurConnecte() const { return utilisateurConnecte; }

private slots:
    void onConnexionClique();
    void onCreerCompteClique();
    void effacerErreur();

private:
    void afficherErreur(const QString& message);

    Ui::FenetreConnexionClass ui;
    Utilisateur utilisateurConnecte;  // NOUVEAU : rempli si la connexion réussit
};