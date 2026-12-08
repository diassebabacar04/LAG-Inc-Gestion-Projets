#include "EcranConnexion.h"

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include "controleur/AuthControleur.h"

EcranConnexion::EcranConnexion(QWidget* parent) : QWidget(parent)
{
    auto* titre = new QLabel("LAG Inc.");
    titre->setObjectName("titreConnexion");
    auto* sousTitre = new QLabel("Gestion de projets et feuilles de temps");

    m_courriel = new QLineEdit;
    m_courriel->setPlaceholderText("nom@lag.com");
    m_motDePasse = new QLineEdit;
    m_motDePasse->setEchoMode(QLineEdit::Password);
    m_message = new QLabel;
    m_message->setObjectName("message");

    auto* bouton = new QPushButton("Se connecter");
    bouton->setObjectName("primaire");
    bouton->setDefault(true);

    auto* form = new QFormLayout;
    form->addRow("Courriel", m_courriel);
    form->addRow("Mot de passe", m_motDePasse);

    auto* carte = new QWidget;
    carte->setObjectName("carte");
    carte->setFixedWidth(380);
    auto* c = new QVBoxLayout(carte);
    c->addWidget(titre, 0, Qt::AlignHCenter);
    c->addWidget(sousTitre, 0, Qt::AlignHCenter);
    c->addSpacing(12);
    c->addLayout(form);
    c->addWidget(m_message);
    c->addWidget(bouton);

    auto* l = new QVBoxLayout(this);
    l->addStretch();
    l->addWidget(carte, 0, Qt::AlignHCenter);
    l->addStretch();

    connect(bouton, &QPushButton::clicked, this, &EcranConnexion::seConnecter);
    connect(m_motDePasse, &QLineEdit::returnPressed, this, &EcranConnexion::seConnecter);
}

void EcranConnexion::vider()
{
    m_motDePasse->clear();
    m_message->clear();
}

void EcranConnexion::seConnecter()
{
    const ResultatConnexion r = AuthControleur().connecter(m_courriel->text(), m_motDePasse->text());
    if (r != ResultatConnexion::Succes) {
        m_message->setText(AuthControleur::message(r));   // « Courriel ou mot de passe invalide. »
        return;
    }
    vider();
    emit connecte();
}
