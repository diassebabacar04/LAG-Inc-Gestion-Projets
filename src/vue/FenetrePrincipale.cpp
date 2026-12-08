#include "FenetrePrincipale.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include "EcranConnexion.h"
#include "EcranMaquette.h"
#include "controleur/AuthControleur.h"
#include "controleur/Session.h"

namespace {

// Couleurs des mockups : menu bleu à gauche, pages blanches.
const char* STYLE = R"(
    QWidget { font-size: 10pt; }
    #menu { background: #1b9ad6; }
    #menu QLabel { color: white; }
    #menu QPushButton { color: white; background: transparent; border: none; text-align: left; padding: 8px 14px; }
    #menu QPushButton:checked { background: rgba(255,255,255,0.25); border-radius: 6px; }
    #menu QPushButton#deconnexion { background: white; color: #1b9ad6; text-align: center; border-radius: 6px; }
    #titrePage { font-size: 18pt; font-weight: 600; }
    #titreConnexion { font-size: 24pt; font-weight: 700; color: #1b9ad6; }
    #sousTitre { color: #59636e; }
    #message { color: #cf222e; }
    #carte { background: white; border: 1px solid #d0d7de; border-radius: 8px; }
    QPushButton#primaire { background: #1f883d; color: white; border-radius: 6px; padding: 6px 14px; }
)";

QString texteRole(Role role)
{
    switch (role) {
    case Role::Administrateur: return "Administrateur";
    case Role::Gestionnaire:   return "Gestionnaire";
    case Role::Employe:        return "Employé";
    }
    return "";
}

}

FenetrePrincipale::FenetrePrincipale(QWidget* parent) : QMainWindow(parent)
{
    setStyleSheet(STYLE);
    resize(1200, 720);

    m_connexion = new EcranConnexion;

    // Menu de gauche.
    auto* menu = new QWidget;
    menu->setObjectName("menu");
    menu->setFixedWidth(220);
    auto* logo = new QLabel("LAG Inc.");
    logo->setStyleSheet("font-size: 16pt; font-weight: 700;");
    m_nom = new QLabel;
    m_role = new QLabel;
    m_menu = new QVBoxLayout;
    auto* deconnexion = new QPushButton("Déconnexion");
    deconnexion->setObjectName("deconnexion");
    auto* m = new QVBoxLayout(menu);
    m->addWidget(logo);
    m->addWidget(m_nom);
    m->addWidget(m_role);
    m->addSpacing(16);
    m->addLayout(m_menu);
    m->addStretch();
    m->addWidget(deconnexion);

    // Un écran par mockup.
    m_pages = new QStackedWidget;
    for (Ecran e : { Ecran::Projets, Ecran::DetailProjet, Ecran::Kanban, Ecran::MesTaches, Ecran::FeuilleTemps,
                     Ecran::Approbations, Ecran::TableauBord, Ecran::Modeles, Ecran::Utilisateurs }) {
        EcranMaquette* ecran = creerEcran(e);
        connect(ecran, &EcranMaquette::aller, this, &FenetrePrincipale::afficher);
        m_ecrans.insert(e, ecran);
        m_pages->addWidget(ecran);
    }

    m_espace = new QWidget;
    auto* h = new QHBoxLayout(m_espace);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(0);
    h->addWidget(menu);
    h->addWidget(m_pages, 1);

    m_racine = new QStackedWidget;
    m_racine->addWidget(m_connexion);
    m_racine->addWidget(m_espace);
    setCentralWidget(m_racine);
    setWindowTitle(Routeur::titreFenetre(Ecran::Connexion));

    connect(m_connexion, &EcranConnexion::connecte, this, &FenetrePrincipale::apresConnexion);
    connect(deconnexion, &QPushButton::clicked, this, &FenetrePrincipale::deconnecter);
}

void FenetrePrincipale::apresConnexion()
{
    const Utilisateur& u = Session::instance().utilisateur();
    m_nom->setText(u.prenom + " " + u.nom);
    m_role->setText(texteRole(u.role));
    construireMenu();
    m_racine->setCurrentWidget(m_espace);
    afficher(Routeur::ecranAccueil(u.role));
}

void FenetrePrincipale::construireMenu()
{
    while (QLayoutItem* item = m_menu->takeAt(0)) {
        delete item->widget();
        delete item;
    }
    for (Ecran e : Routeur::menu(Session::instance().utilisateur().role)) {   // seulement les boutons permis
        auto* b = new QPushButton(Routeur::titre(e));
        b->setCheckable(true);
        b->setProperty("ecran", static_cast<int>(e));
        connect(b, &QPushButton::clicked, this, [this, e] { afficher(e); });
        m_menu->addWidget(b);
    }
}

void FenetrePrincipale::afficher(Ecran ecran)
{
    if (!Routeur::peutAccederMaintenant(ecran) || !m_ecrans.contains(ecran)) return;
    m_pages->setCurrentWidget(m_ecrans.value(ecran));
    setWindowTitle(Routeur::titreFenetre(ecran));
    for (int i = 0; i < m_menu->count(); ++i) {
        auto* b = qobject_cast<QPushButton*>(m_menu->itemAt(i)->widget());
        if (b) b->setChecked(b->property("ecran").toInt() == static_cast<int>(ecran));
    }
}

void FenetrePrincipale::deconnecter()
{
    AuthControleur().deconnecter();
    m_connexion->vider();
    m_racine->setCurrentWidget(m_connexion);
    setWindowTitle(Routeur::titreFenetre(Ecran::Connexion));
}
