#include "Dialogues.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include "controleur/AuthControleur.h"
#include "controleur/ProjetControleur.h"

namespace {

QLabel* titreDialogue(const QString& texte)
{
    auto* t = new QLabel(texte);
    t->setStyleSheet("font-size: 13pt; font-weight: 600;");
    return t;
}

QLabel* zoneMessage()
{
    auto* m = new QLabel;
    m->setObjectName("message");
    m->setWordWrap(true);
    return m;
}

QDialogButtonBox* boutons(QDialog* d, const QString& texteOk)
{
    auto* b = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    b->button(QDialogButtonBox::Ok)->setText(texteOk);
    b->button(QDialogButtonBox::Ok)->setObjectName("primaire");
    b->button(QDialogButtonBox::Cancel)->setText("Annuler");
    QObject::connect(b, &QDialogButtonBox::rejected, d, &QDialog::reject);
    return b;
}

QDoubleSpinBox* champHeures(double maximum)
{
    auto* h = new QDoubleSpinBox;
    h->setRange(0, maximum);
    h->setDecimals(1);
    h->setSuffix(" h");
    return h;
}

}

// ---------------- Inscription ----------------

DialogInscription::DialogInscription(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("LAG Inc. — Créer un compte");
    setMinimumWidth(380);

    m_nom = new QLineEdit;
    m_prenom = new QLineEdit;
    m_courriel = new QLineEdit;
    m_courriel->setPlaceholderText("prenom.nom@lag.com");
    m_motDePasse = new QLineEdit;
    m_motDePasse->setEchoMode(QLineEdit::Password);
    m_message = zoneMessage();

    auto* aide = new QLabel("Votre demande sera validée par l'administrateur, qui choisira votre rôle.");
    aide->setObjectName("sousTitre");
    aide->setWordWrap(true);

    auto* form = new QFormLayout;
    form->addRow("Nom", m_nom);
    form->addRow("Prénom", m_prenom);
    form->addRow("Courriel", m_courriel);
    form->addRow("Mot de passe", m_motDePasse);

    QDialogButtonBox* b = boutons(this, "Envoyer la demande");
    connect(b, &QDialogButtonBox::accepted, this, &DialogInscription::envoyer);

    auto* l = new QVBoxLayout(this);
    l->addWidget(titreDialogue("Créer un compte"));
    l->addWidget(aide);
    l->addLayout(form);
    l->addWidget(m_message);
    l->addWidget(b);
}

void DialogInscription::envoyer()
{
    AuthControleur auth;
    const ResultatInscription r = auth.inscrire(m_nom->text(), m_prenom->text(),
                                                m_courriel->text(), m_motDePasse->text());
    if (r != ResultatInscription::Succes) {
        m_message->setText(AuthControleur::message(r));
        return;
    }
    QMessageBox::information(this, "Demande envoyée", AuthControleur::message(r));
    accept();
}

// ---------------- Projet ----------------

DialogProjet::DialogProjet(QWidget* parent) : QDialog(parent)
{
    setWindowTitle("LAG Inc. — Nouveau projet");
    setMinimumWidth(440);

    m_code = new QLineEdit;
    m_code->setPlaceholderText("PRJ-004");
    m_nom = new QLineEdit;
    m_description = new QTextEdit;
    m_description->setFixedHeight(70);
    m_heures = champHeures(100000);
    m_debut = new QDateEdit(QDate::currentDate());
    m_debut->setCalendarPopup(true);
    m_debut->setDisplayFormat("yyyy-MM-dd");
    m_fin = new QDateEdit(QDate::currentDate().addMonths(3));
    m_fin->setCalendarPopup(true);
    m_fin->setDisplayFormat("yyyy-MM-dd");
    m_message = zoneMessage();

    auto* form = new QFormLayout;
    form->addRow("Code", m_code);
    form->addRow("Nom du projet", m_nom);
    form->addRow("Description", m_description);
    form->addRow("Heures prévues", m_heures);
    form->addRow("Date de début", m_debut);
    form->addRow("Échéance", m_fin);

    QDialogButtonBox* b = boutons(this, "Créer le projet");
    connect(b, &QDialogButtonBox::accepted, this, &DialogProjet::creer);

    auto* l = new QVBoxLayout(this);
    l->addWidget(titreDialogue("Nouveau projet"));
    l->addLayout(form);
    l->addWidget(m_message);
    l->addWidget(b);
}

void DialogProjet::creer()
{
    Projet p;
    p.code = m_code->text();
    p.nom = m_nom->text();
    p.description = m_description->toPlainText();
    p.heuresPrevues = m_heures->value();
    p.dateDebut = m_debut->date();
    p.dateFin = m_fin->date();

    const ResultatProjet r = ProjetControleur().creer(p);
    if (r != ResultatProjet::Succes) {
        m_message->setText(ProjetControleur::message(r));
        return;
    }
    m_idCree = p.id;
    accept();
}

// ---------------- Tâche ----------------

DialogTache::DialogTache(const QString& titreParent, QWidget* parent) : QDialog(parent)
{
    const bool sousTache = !titreParent.isEmpty();
    setWindowTitle(sousTache ? "LAG Inc. — Nouvelle sous-tâche" : "LAG Inc. — Nouvelle tâche");
    setMinimumWidth(420);

    m_titre = new QLineEdit;
    m_description = new QTextEdit;
    m_description->setFixedHeight(70);
    m_heures = champHeures(10000);
    m_message = zoneMessage();

    auto* form = new QFormLayout;
    form->addRow("Nom", m_titre);
    form->addRow("Description", m_description);
    form->addRow("Heures estimées", m_heures);

    QDialogButtonBox* b = boutons(this, sousTache ? "Ajouter la sous-tâche" : "Ajouter la tâche");
    connect(b, &QDialogButtonBox::accepted, this, &QDialog::accept);

    auto* l = new QVBoxLayout(this);
    l->addWidget(titreDialogue(sousTache ? "Nouvelle sous-tâche" : "Nouvelle tâche"));
    if (sousTache) {
        auto* p = new QLabel("Sous-tâche de « " + titreParent + " »");
        p->setObjectName("sousTitre");
        l->addWidget(p);
    }
    l->addLayout(form);
    l->addWidget(m_message);
    l->addWidget(b);
}

QString DialogTache::titre() const { return m_titre->text(); }
QString DialogTache::description() const { return m_description->toPlainText(); }
double DialogTache::heures() const { return m_heures->value(); }
void DialogTache::afficherErreur(const QString& texte) { m_message->setText(texte); }

// ---------------- Assignation ----------------

DialogAssigner::DialogAssigner(const QString& titreTache, const QList<Utilisateur>& employes,
                               int idActuel, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("LAG Inc. — Assigner un employé");
    setMinimumWidth(380);

    m_employes = new QComboBox;
    for (const Utilisateur& e : employes) {
        m_employes->addItem(e.nomAffiche() + "  (" + e.courriel + ")", e.id);
        if (e.id == idActuel) m_employes->setCurrentIndex(m_employes->count() - 1);
    }

    QDialogButtonBox* b = boutons(this, "Assigner");
    connect(b, &QDialogButtonBox::accepted, this, &QDialog::accept);
    b->button(QDialogButtonBox::Ok)->setEnabled(!employes.isEmpty());

    auto* t = new QLabel("Tâche : « " + titreTache + " »");
    t->setObjectName("sousTitre");

    auto* l = new QVBoxLayout(this);
    l->addWidget(titreDialogue("Assigner un employé"));
    l->addWidget(t);
    l->addWidget(m_employes);
    l->addWidget(b);
}

int DialogAssigner::idChoisi() const
{
    return m_employes->currentData().toInt();
}
