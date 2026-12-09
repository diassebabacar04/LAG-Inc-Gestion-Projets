#include "FenetrePrincipale.h"

#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "EcranApprobations.h"
#include "EcranConnexion.h"
#include "EcranDetailProjet.h"
#include "EcranFeuilleTemps.h"
#include "EcranMesTaches.h"
#include "EcranModeles.h"
#include "EcranProjets.h"
#include "EcranTableauBord.h"
#include "EcranUtilisateurs.h"
#include "controleur/AuthControleur.h"
#include "controleur/Session.h"

FenetrePrincipale::FenetrePrincipale(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle(Routeur::titreFenetre(Ecran::Connexion));
    resize(1320, 780);

    // ---- Menu latéral ----
    auto* menu = new QFrame;
    menu->setObjectName("menuLateral");
    menu->setFixedWidth(190);
    m_nomUtilisateur = new QLabel;
    m_nomUtilisateur->setObjectName("nomUtilisateur");
    m_roleUtilisateur = new QLabel;
    m_roleUtilisateur->setObjectName("roleUtilisateur");
    auto* logo = new QLabel("LAG Inc.");
    logo->setStyleSheet("font-size: 15pt; font-weight: 700;");
    m_boutonsMenu = new QVBoxLayout;
    m_boutonsMenu->setSpacing(2);
    m_groupeMenu = new QButtonGroup(this);
    auto* motDePasse = new QPushButton("Mon mot de passe");   // sprint 5 (US-03)
    auto* deconnexion = new QPushButton("Déconnexion");
    deconnexion->setObjectName("boutonDeconnexion");

    auto* m = new QVBoxLayout(menu);
    m->setContentsMargins(12, 16, 12, 16);
    m->addWidget(logo);
    m->addSpacing(10);
    m->addWidget(m_nomUtilisateur);
    m->addWidget(m_roleUtilisateur);
    m->addSpacing(16);
    m->addLayout(m_boutonsMenu);
    m->addStretch();
    m->addWidget(motDePasse);
    m->addWidget(deconnexion);

    // ---- Écrans ----
    m_pages = new QStackedWidget;
    m_projets = new EcranProjets;
    m_detail = new EcranDetailProjet;
    m_utilisateurs = new EcranUtilisateurs;
    m_ecrans.insert(Ecran::Projets, m_projets);
    m_ecrans.insert(Ecran::DetailProjet, m_detail);
    m_ecrans.insert(Ecran::Kanban, m_detail);
    m_ecrans.insert(Ecran::Utilisateurs, m_utilisateurs);
    m_mesTaches = new EcranMesTaches;
    m_feuille = new EcranFeuilleTemps;
    m_approbations = new EcranApprobations;
    m_tableauBord = new EcranTableauBord;
    m_modeles = new EcranModeles;
    m_ecrans.insert(Ecran::MesTaches, m_mesTaches);
    m_ecrans.insert(Ecran::FeuilleTemps, m_feuille);
    m_ecrans.insert(Ecran::Approbations, m_approbations);
    m_ecrans.insert(Ecran::TableauBord, m_tableauBord);
    m_ecrans.insert(Ecran::Modeles, m_modeles);
    for (QWidget* w : m_ecrans) if (m_pages->indexOf(w) < 0) m_pages->addWidget(w);

    m_espace = new QWidget;
    auto* e = new QHBoxLayout(m_espace);
    e->setContentsMargins(0, 0, 0, 0);
    e->setSpacing(0);
    e->addWidget(menu);
    e->addWidget(m_pages, 1);

    // ---- Racine : connexion ou espace de travail ----
    m_connexion = new EcranConnexion;
    m_racine = new QStackedWidget;
    m_racine->addWidget(m_connexion);
    m_racine->addWidget(m_espace);
    setCentralWidget(m_racine);

    connect(m_connexion, &EcranConnexion::connecte, this, &FenetrePrincipale::apresConnexion);
    connect(deconnexion, &QPushButton::clicked, this, &FenetrePrincipale::deconnecter);
    connect(m_projets, &EcranProjets::projetChoisi, this, &FenetrePrincipale::ouvrirProjet);
    connect(m_detail, &EcranDetailProjet::retour, this, [this] { afficher(Ecran::Projets); });
    connect(m_detail, &EcranDetailProjet::projetSupprime, this, [this] { afficher(Ecran::Projets); });
    connect(m_mesTaches, &EcranMesTaches::projetChoisi, this, &FenetrePrincipale::ouvrirProjet);
    connect(m_modeles, &EcranModeles::projetChoisi, this, &FenetrePrincipale::ouvrirProjet);
    connect(motDePasse, &QPushButton::clicked, this, [this] { DialogMotDePasse(this).exec(); });
}

void FenetrePrincipale::construireMenu()
{
    for (QPushButton* b : m_boutons) { m_groupeMenu->removeButton(b); delete b; }
    m_boutons.clear();

    const Utilisateur& u = Session::instance().utilisateur();
    m_nomUtilisateur->setText(u.prenom + " " + u.nom);
    m_roleUtilisateur->setText(roleEnTexte(u.role));

    for (Ecran ecran : Routeur::menu(u.role)) {
        auto* b = new QPushButton(Routeur::titre(ecran));
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        m_groupeMenu->addButton(b);
        m_boutonsMenu->addWidget(b);
        m_boutons.insert(ecran, b);
        connect(b, &QPushButton::clicked, this, [this, ecran] { afficher(ecran); });
    }
}

void FenetrePrincipale::apresConnexion()
{
    construireMenu();
    m_feuille->allerA(QDate::currentDate());   // nouvelle session : semaine en cours
    m_racine->setCurrentWidget(m_espace);
    afficher(Routeur::ecranAccueil(Session::instance().utilisateur().role));
}

void FenetrePrincipale::afficher(Ecran ecran)
{
    if (!Routeur::peutAccederMaintenant(ecran)) return;   // droits vérifiés par le Routeur (US-02)
    if (ecran == Ecran::Connexion) { deconnecter(); return; }

    if (ecran == Ecran::Projets) m_projets->recharger();
    if (ecran == Ecran::Utilisateurs) m_utilisateurs->recharger();
    if (ecran == Ecran::MesTaches)    m_mesTaches->recharger();
    if (ecran == Ecran::FeuilleTemps) m_feuille->recharger();
    if (ecran == Ecran::Approbations) m_approbations->recharger();
    if (ecran == Ecran::TableauBord)  m_tableauBord->recharger();
    if (ecran == Ecran::Modeles)      m_modeles->recharger();

    m_pages->setCurrentWidget(m_ecrans.value(ecran));
    setWindowTitle(Routeur::titreFenetre(ecran));
    const Ecran bouton = (ecran == Ecran::DetailProjet || ecran == Ecran::Kanban) ? Ecran::Projets : ecran;
    if (QPushButton* b = m_boutons.value(bouton, nullptr)) b->setChecked(true);
}

void FenetrePrincipale::ouvrirProjet(int idProjet)
{
    if (!Routeur::peutAccederMaintenant(Ecran::DetailProjet)) return;
    if (!m_detail->charger(idProjet)) {
        QMessageBox::warning(this, "Projet", "Ce projet n'est pas accessible.");
        return;
    }
    afficher(Ecran::DetailProjet);
}

void FenetrePrincipale::deconnecter()
{
    AuthControleur().deconnecter();
    m_connexion->vider();
    m_racine->setCurrentWidget(m_connexion);
    setWindowTitle(Routeur::titreFenetre(Ecran::Connexion));
}
