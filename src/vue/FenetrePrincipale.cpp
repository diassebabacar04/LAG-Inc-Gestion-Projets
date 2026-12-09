#include "FenetrePrincipale.h"

#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include "EcranConnexion.h"
#include "EcranDetailProjet.h"
#include "EcranProjets.h"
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
    for (Ecran e : { Ecran::MesTaches, Ecran::FeuilleTemps, Ecran::Approbations, Ecran::TableauBord, Ecran::Modeles }) {
        m_ecrans.insert(e, pageAVenir(Routeur::titre(e)));
    }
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
}

QWidget* FenetrePrincipale::pageAVenir(const QString& titre)
{
    auto* page = new QWidget;
    page->setObjectName("page");
    auto* t = new QLabel(titre);
    t->setObjectName("titrePage");
    auto* s = new QLabel("Cet écran sera développé dans un prochain sprint.");
    s->setObjectName("sousTitre");
    auto* l = new QVBoxLayout(page);
    l->setContentsMargins(24, 20, 24, 20);
    l->addWidget(t);
    l->addWidget(s);
    l->addStretch();
    return page;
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
    m_racine->setCurrentWidget(m_espace);
    afficher(Routeur::ecranAccueil(Session::instance().utilisateur().role));
}

void FenetrePrincipale::afficher(Ecran ecran)
{
    if (!Routeur::peutAccederMaintenant(ecran)) return;   // droits vérifiés par le Routeur (US-02)
    if (ecran == Ecran::Connexion) { deconnecter(); return; }

    if (ecran == Ecran::Projets) m_projets->recharger();
    if (ecran == Ecran::Utilisateurs) m_utilisateurs->recharger();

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
