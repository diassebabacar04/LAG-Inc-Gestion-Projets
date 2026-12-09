#include "EcranConnexion.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "controleur/AuthControleur.h"

EcranConnexion::EcranConnexion(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    auto* titre = new QLabel("LAG Inc.");
    titre->setObjectName("titrePage");
    titre->setAlignment(Qt::AlignCenter);
    auto* sousTitre = new QLabel("Gestion de projets et du temps");
    sousTitre->setObjectName("sousTitre");
    sousTitre->setAlignment(Qt::AlignCenter);

    m_courriel = new QLineEdit;
    m_courriel->setPlaceholderText("Courriel");
    m_motDePasse = new QLineEdit;
    m_motDePasse->setPlaceholderText("Mot de passe");
    m_motDePasse->setEchoMode(QLineEdit::Password);
    m_message = new QLabel;
    m_message->setObjectName("message");
    m_message->setWordWrap(true);

    auto* boutonConnexion = new QPushButton("Se connecter");
    boutonConnexion->setObjectName("primaire");
    boutonConnexion->setDefault(true);

    auto* lienCompte = new QPushButton("Pas de compte ? Créer un compte");
    lienCompte->setObjectName("lien");
    lienCompte->setCursor(Qt::PointingHandCursor);

    auto* carte = new QFrame;
    carte->setObjectName("carteConnexion");
    carte->setFixedWidth(360);
    auto* c = new QVBoxLayout(carte);
    c->setContentsMargins(28, 26, 28, 22);
    c->setSpacing(10);
    c->addWidget(titre);
    c->addWidget(sousTitre);
    c->addSpacing(8);
    c->addWidget(new QLabel("Courriel"));
    c->addWidget(m_courriel);
    c->addWidget(new QLabel("Mot de passe"));
    c->addWidget(m_motDePasse);
    c->addWidget(m_message);
    c->addWidget(boutonConnexion);
    c->addWidget(lienCompte, 0, Qt::AlignCenter);

    auto* centre = new QHBoxLayout;
    centre->addStretch();
    centre->addWidget(carte);
    centre->addStretch();
    auto* l = new QVBoxLayout(this);
    l->addStretch();
    l->addLayout(centre);
    l->addStretch();

    connect(boutonConnexion, &QPushButton::clicked, this, &EcranConnexion::seConnecter);
    connect(m_motDePasse, &QLineEdit::returnPressed, this, &EcranConnexion::seConnecter);
    connect(lienCompte, &QPushButton::clicked, this, [this] { DialogInscription(this).exec(); });
}

void EcranConnexion::vider()
{
    m_courriel->clear();
    m_motDePasse->clear();
    m_message->clear();
}

void EcranConnexion::seConnecter()
{
    AuthControleur auth;
    const ResultatConnexion r = auth.connecter(m_courriel->text(), m_motDePasse->text());
    if (r != ResultatConnexion::Succes) {
        m_message->setText(AuthControleur::message(r));
        return;
    }
    vider();
    emit connecte();
}
