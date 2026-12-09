#include "EcranUtilisateurs.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "controleur/UtilisateurControleur.h"

namespace {

QTableWidget* tableau(const QStringList& colonnes)
{
    auto* t = new QTableWidget(0, colonnes.size());
    t->setHorizontalHeaderLabels(colonnes);
    t->horizontalHeader()->setStretchLastSection(true);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    t->verticalHeader()->hide();
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionMode(QAbstractItemView::NoSelection);
    t->setShowGrid(false);
    t->setAlternatingRowColors(true);
    return t;
}

QTableWidgetItem* cellule(const QString& texte)
{
    return new QTableWidgetItem(texte);
}

}

EcranUtilisateurs::EcranUtilisateurs(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    auto* titre = new QLabel("Gestion des utilisateurs");
    titre->setObjectName("titrePage");

    m_titreDemandes = new QLabel;
    m_titreDemandes->setStyleSheet("font-size: 12pt; font-weight: 600;");
    m_aucuneDemande = new QLabel("Aucune demande en attente.");
    m_aucuneDemande->setObjectName("sousTitre");
    m_demandes = tableau({ "Nom", "Courriel", "Rôle à donner", "Actions" });
    m_demandes->setMaximumHeight(190);

    auto* titreComptes = new QLabel("Tous les utilisateurs");
    titreComptes->setStyleSheet("font-size: 12pt; font-weight: 600;");
    m_comptes = tableau({ "Nom", "Courriel", "Rôle", "Statut", "Actions" });

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addWidget(titre);
    l->addSpacing(6);
    l->addWidget(m_titreDemandes);
    l->addWidget(m_aucuneDemande);
    l->addWidget(m_demandes);
    l->addSpacing(10);
    l->addWidget(titreComptes);
    l->addWidget(m_comptes, 1);
}

void EcranUtilisateurs::recharger()
{
    UtilisateurControleur uc;

    // ---- Demandes en attente ----
    const QList<Utilisateur> demandes = uc.listerDemandes();
    m_titreDemandes->setText(QString("Demandes d'inscription en attente (%1)").arg(demandes.size()));
    m_aucuneDemande->setVisible(demandes.isEmpty());
    m_demandes->setVisible(!demandes.isEmpty());
    m_demandes->setRowCount(demandes.size());

    for (int i = 0; i < demandes.size(); ++i) {
        const Utilisateur d = demandes.at(i);
        m_demandes->setItem(i, 0, cellule(d.prenom + " " + d.nom));
        m_demandes->setItem(i, 1, cellule(d.courriel));

        auto* role = new QComboBox;
        role->addItem("Employé", static_cast<int>(Role::Employe));
        role->addItem("Gestionnaire", static_cast<int>(Role::Gestionnaire));
        m_demandes->setCellWidget(i, 2, role);

        auto* accepter = new QPushButton("Accepter");
        accepter->setObjectName("primaire");
        auto* refuser = new QPushButton("Refuser");
        refuser->setObjectName("danger");
        auto* actions = new QWidget;
        auto* a = new QHBoxLayout(actions);
        a->setContentsMargins(4, 2, 4, 2);
        a->addWidget(accepter);
        a->addWidget(refuser);
        a->addStretch();
        m_demandes->setCellWidget(i, 3, actions);

        connect(accepter, &QPushButton::clicked, this, [this, d, role] {
            const Role r = static_cast<Role>(role->currentData().toInt());
            if (UtilisateurControleur().accepter(d.id, r)) {
                QMessageBox::information(this, "Compte validé",
                    d.prenom + " " + d.nom + " peut maintenant se connecter (" + roleEnTexte(r) + ").");
            }
            QTimer::singleShot(0, this, &EcranUtilisateurs::recharger);   // après la fin du clic
        });
        connect(refuser, &QPushButton::clicked, this, [this, d] {
            if (QMessageBox::question(this, "Refuser la demande",
                    "Refuser et supprimer la demande de " + d.prenom + " " + d.nom + " ?") == QMessageBox::Yes) {
                UtilisateurControleur().refuser(d.id);
                QTimer::singleShot(0, this, &EcranUtilisateurs::recharger);
            }
        });
    }
    m_demandes->resizeColumnsToContents();
    m_demandes->horizontalHeader()->setStretchLastSection(true);
    m_demandes->verticalHeader()->setDefaultSectionSize(38);

    // ---- Tous les comptes ----
    const QList<Utilisateur> comptes = uc.listerTous();
    m_comptes->setRowCount(comptes.size());
    for (int i = 0; i < comptes.size(); ++i) {
        const Utilisateur& u = comptes.at(i);
        m_comptes->setItem(i, 0, cellule(u.nomAffiche()));
        m_comptes->setItem(i, 1, cellule(u.courriel));
        m_comptes->setItem(i, 2, cellule(roleEnTexte(u.role)));
        auto* statut = cellule(u.actif ? "Actif" : "Inactif");
        statut->setForeground(QColor(u.actif ? "#1a7f37" : "#59636e"));
        m_comptes->setItem(i, 3, statut);

        // Sprint 5 (US-05) : modifier ou désactiver (pas l'administrateur, pas un compte inactif).
        m_comptes->removeCellWidget(i, 4);
        if (!u.actif || u.role == Role::Administrateur) continue;
        auto* modifier = new QPushButton("Modifier");
        auto* desactiver = new QPushButton("Désactiver");
        desactiver->setObjectName("danger");
        auto* actions = new QWidget;
        auto* a = new QHBoxLayout(actions);
        a->setContentsMargins(4, 2, 4, 2);
        a->addWidget(modifier);
        a->addWidget(desactiver);
        a->addStretch();
        m_comptes->setCellWidget(i, 4, actions);

        connect(modifier, &QPushButton::clicked, this, [this, u] {
            DialogCompte d(u, this);
            if (d.exec() == QDialog::Accepted) QTimer::singleShot(0, this, &EcranUtilisateurs::recharger);
        });
        connect(desactiver, &QPushButton::clicked, this, [this, u] {
            if (QMessageBox::warning(this, "Désactiver le compte",
                    "Désactiver définitivement le compte de " + u.prenom + " " + u.nom
                    + " ?\nIl ne pourra plus jamais se connecter.",
                    QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) return;
            UtilisateurControleur().desactiver(u.id);
            QTimer::singleShot(0, this, &EcranUtilisateurs::recharger);
        });
    }
    m_comptes->verticalHeader()->setDefaultSectionSize(38);
    m_comptes->resizeColumnsToContents();
    m_comptes->horizontalHeader()->setStretchLastSection(true);
}
