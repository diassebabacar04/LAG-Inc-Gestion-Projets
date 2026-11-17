#pragma once
#include <QMainWindow>
#include <QMap>
#include "../modele/Role.h"          // contrat d'Aziz
#include "../controleur/Routeur.h"   // contrat d'Aziz (enum Ecran)

class QPushButton;
class EcranConnexion;
namespace Ui { class FenetrePrincipale; }

// VUE : fenêtre principale de l'application.
// À gauche : le menu (seulement les boutons permis par Routeur::menu(role)).
// À droite : un QStackedWidget qui contient tous les écrans, un seul visible à la fois.
class FenetrePrincipale : public QMainWindow
{
    Q_OBJECT

public:
    explicit FenetrePrincipale(QWidget *parent = nullptr);
    ~FenetrePrincipale();

public slots:
    // Affiche un écran, seulement si Routeur::peutAcceder le permet (contrat du plan)
    void afficher(Ecran ecran);

private slots:
    void onConnexionReussie();
    void onDeconnexionClique();

private:
    void ajouterEcran(Ecran ecran, QWidget *widget);
    void construireMenu(Role role);
    void viderMenu();
    void mettreEnEvidence(Ecran ecran);
    static QString titreEcran(Ecran ecran);
    static QString texteRole(Role role);

    Ui::FenetrePrincipale *ui;
    EcranConnexion *ecranConnexion = nullptr;
    QMap<Ecran, QWidget*> ecrans;            // chaque écran et son widget
    QMap<Ecran, QPushButton*> boutonsMenu;   // chaque bouton du menu
    Ecran ecranCourant = Ecran::Connexion;
};
