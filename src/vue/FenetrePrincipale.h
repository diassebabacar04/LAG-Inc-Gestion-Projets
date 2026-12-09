#pragma once

#include <QMainWindow>
#include <QMap>
#include "controleur/Routeur.h"

class EcranApprobations;
class EcranConnexion;
class EcranDetailProjet;
class EcranFeuilleTemps;
class EcranMesTaches;
class EcranModeles;
class EcranProjets;
class EcranTableauBord;
class EcranUtilisateurs;
class QButtonGroup;
class QLabel;
class QPushButton;
class QStackedWidget;
class QVBoxLayout;

// Fenêtre principale : connexion, puis menu latéral bleu (mockups) + écrans.
// Chaque changement d'écran passe par le Routeur (droits selon le rôle).
class FenetrePrincipale : public QMainWindow {
    Q_OBJECT
public:
    explicit FenetrePrincipale(QWidget* parent = nullptr);

    void afficher(Ecran ecran);
    void ouvrirProjet(int idProjet);
    void apresConnexion();
    void deconnecter();

private:
    void construireMenu();

    QStackedWidget* m_racine;        // connexion | espace de travail
    EcranConnexion* m_connexion;
    QWidget* m_espace;
    QLabel *m_nomUtilisateur, *m_roleUtilisateur;
    QVBoxLayout* m_boutonsMenu;
    QButtonGroup* m_groupeMenu;
    QMap<Ecran, QPushButton*> m_boutons;
    QStackedWidget* m_pages;
    QMap<Ecran, QWidget*> m_ecrans;
    EcranProjets* m_projets;
    EcranDetailProjet* m_detail;
    EcranUtilisateurs* m_utilisateurs;
    // Sprint 5.
    EcranMesTaches* m_mesTaches;
    EcranFeuilleTemps* m_feuille;
    EcranApprobations* m_approbations;
    EcranTableauBord* m_tableauBord;
    EcranModeles* m_modeles;
};
