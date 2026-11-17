#include "FenetrePrincipale.h"
#include "ui_FenetrePrincipale.h"

#include "EcranConnexion.h"
#include "EcranProjets.h"
#include "EcranDetailProjet.h"
#include "EcranKanban.h"
#include "EcranMesTaches.h"
#include "EcranFeuilleTemps.h"
#include "EcranApprobations.h"
#include "EcranTableauBord.h"
#include "EcranModeles.h"
#include "EcranUtilisateurs.h"

#include "../controleur/AuthControleur.h"   // contrats d'Aziz
#include "../controleur/Session.h"

#include <QMessageBox>
#include <QPushButton>

FenetrePrincipale::FenetrePrincipale(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::FenetrePrincipale)
{
    ui->setupUi(this);

    // 1. Créer tous les écrans et les ranger dans la pile (QStackedWidget)
    ecranConnexion = new EcranConnexion(this);
    EcranProjets *ecranProjets = new EcranProjets(this);
    EcranDetailProjet *ecranDetail = new EcranDetailProjet(this);
    EcranKanban *ecranKanban = new EcranKanban(this);
    EcranMesTaches *ecranMesTaches = new EcranMesTaches(this);

    ajouterEcran(Ecran::Connexion, ecranConnexion);
    ajouterEcran(Ecran::Projets, ecranProjets);
    ajouterEcran(Ecran::DetailProjet, ecranDetail);
    ajouterEcran(Ecran::Kanban, ecranKanban);
    ajouterEcran(Ecran::MesTaches, ecranMesTaches);
    ajouterEcran(Ecran::FeuilleTemps, new EcranFeuilleTemps(this));
    ajouterEcran(Ecran::Approbations, new EcranApprobations(this));
    ajouterEcran(Ecran::TableauBord, new EcranTableauBord(this));
    ajouterEcran(Ecran::Modeles, new EcranModeles(this));
    ajouterEcran(Ecran::Utilisateurs, new EcranUtilisateurs(this));

    // 2. Relier les signaux aux slots
    connect(ecranConnexion, &EcranConnexion::connexionReussie,
            this, &FenetrePrincipale::onConnexionReussie);
    connect(ui->boutonDeconnexion, &QPushButton::clicked,
            this, &FenetrePrincipale::onDeconnexionClique);

    // Boutons de transition à l'intérieur des écrans (ex. « Ouvrir le projet »)
    connect(ecranProjets, &EcranProjets::navigationDemandee, this, &FenetrePrincipale::afficher);
    connect(ecranDetail, &EcranDetailProjet::navigationDemandee, this, &FenetrePrincipale::afficher);
    connect(ecranKanban, &EcranKanban::navigationDemandee, this, &FenetrePrincipale::afficher);
    connect(ecranMesTaches, &EcranMesTaches::navigationDemandee, this, &FenetrePrincipale::afficher);

    // 3. Au démarrage : écran de connexion, sans menu
    afficher(Ecran::Connexion);
}

FenetrePrincipale::~FenetrePrincipale()
{
    delete ui;
}

void FenetrePrincipale::ajouterEcran(Ecran ecran, QWidget *widget)
{
    ui->pileEcrans->addWidget(widget);
    ecrans.insert(ecran, widget);
}

void FenetrePrincipale::afficher(Ecran ecran)
{
    // L'écran Connexion est accessible à tous. Les autres demandent une session
    // ouverte ET la permission du Routeur, même si le menu cache déjà le bouton (ENF-05).
    if (ecran != Ecran::Connexion) {
        if (!Session::instance().estConnecte()) {
            return;
        }
        Role role = Session::instance().utilisateur().role;
        if (!Routeur::peutAcceder(role, ecran)) {
            QMessageBox::warning(this, "Accès refusé",
                                 "Vous n'avez pas accès à l'écran « " + titreEcran(ecran) + " ».");
            mettreEnEvidence(ecranCourant);   // on remet le bon bouton en évidence
            return;
        }
    }

    ui->pileEcrans->setCurrentWidget(ecrans.value(ecran));
    ui->menuLateral->setVisible(ecran != Ecran::Connexion);   // pas de menu avant la connexion
    setWindowTitle("LAG Inc. – " + titreEcran(ecran));
    ecranCourant = ecran;
    mettreEnEvidence(ecran);
}

void FenetrePrincipale::onConnexionReussie()
{
    // L'AuthControleur a rempli la Session : on sait qui est connecté
    const Utilisateur &utilisateur = Session::instance().utilisateur();
    ui->labelUtilisateur->setText(utilisateur.prenom + " " + utilisateur.nom);
    ui->labelRole->setText(texteRole(utilisateur.role));

    construireMenu(utilisateur.role);
    afficher(Routeur::ecranAccueil(utilisateur.role));   // écran d'accueil selon le rôle
}

void FenetrePrincipale::onDeconnexionClique()
{
    AuthControleur auth;
    auth.deconnecter();          // vide la Session

    viderMenu();
    ui->labelUtilisateur->clear();
    ui->labelRole->clear();
    ecranConnexion->reinitialiser();
    afficher(Ecran::Connexion);
}

void FenetrePrincipale::construireMenu(Role role)
{
    viderMenu();

    // Un bouton par écran permis : la liste vient du Routeur (contrat d'Aziz)
    for (Ecran ecran : Routeur::menu(role)) {
        QPushButton *bouton = new QPushButton(titreEcran(ecran), ui->menuLateral);
        bouton->setCheckable(true);   // « coché » = écran affiché (mis en évidence)
        bouton->setCursor(Qt::PointingHandCursor);
        ui->layoutBoutonsMenu->addWidget(bouton);
        boutonsMenu.insert(ecran, bouton);

        // Au clic, on affiche l'écran de ce bouton.
        // [this, ecran] : la lambda garde une copie de « ecran » pour ce bouton précis.
        connect(bouton, &QPushButton::clicked, this, [this, ecran]() {
            afficher(ecran);
        });
    }
}

void FenetrePrincipale::viderMenu()
{
    for (QPushButton *bouton : boutonsMenu) {
        delete bouton;   // supprime le bouton : Qt le retire aussi du menu
    }
    boutonsMenu.clear();
}

void FenetrePrincipale::mettreEnEvidence(Ecran ecran)
{
    for (Ecran cle : boutonsMenu.keys()) {
        boutonsMenu.value(cle)->setChecked(cle == ecran);
    }
}

QString FenetrePrincipale::titreEcran(Ecran ecran)
{
    switch (ecran) {
    case Ecran::Connexion:    return "Connexion";
    case Ecran::Projets:      return "Projets";
    case Ecran::DetailProjet: return "Détail du projet";
    case Ecran::Kanban:       return "Kanban";
    case Ecran::MesTaches:    return "Mes tâches";
    case Ecran::FeuilleTemps: return "Feuille de temps";
    case Ecran::Approbations: return "Approbations";
    case Ecran::TableauBord:  return "Tableau de bord";
    case Ecran::Modeles:      return "Modèles";
    case Ecran::Utilisateurs: return "Utilisateurs";
    }
    return "";
}

QString FenetrePrincipale::texteRole(Role role)
{
    switch (role) {
    case Role::Administrateur: return "Administrateur";
    case Role::Gestionnaire:   return "Gestionnaire";
    case Role::Employe:        return "Employé";
    }
    return "";
}
