#pragma once

#include <QMainWindow>
#include <QMap>
#include "controleur/Routeur.h"

class EcranConnexion;
class QLabel;
class QStackedWidget;
class QVBoxLayout;

// Fenêtre principale (#45, Babacar) : menu latéral selon le rôle + écrans dans un QStackedWidget.
class FenetrePrincipale : public QMainWindow {
    Q_OBJECT
public:
    explicit FenetrePrincipale(QWidget* parent = nullptr);

    // Affiche un écran seulement si le Routeur le permet (ENF-05).
    void afficher(Ecran ecran);

private:
    void apresConnexion();
    void deconnecter();
    void construireMenu();

    QStackedWidget* m_racine;     // Connexion ou espace connecté
    EcranConnexion* m_connexion;
    QWidget* m_espace;
    QLabel* m_nom;
    QLabel* m_role;
    QVBoxLayout* m_menu;
    QStackedWidget* m_pages;
    QMap<Ecran, QWidget*> m_ecrans;
};
