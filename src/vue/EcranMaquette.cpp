#include "EcranMaquette.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

EcranMaquette::EcranMaquette(const QString& titre, const QString& sousTitre, const QStringList& colonnes,
                             const QList<QStringList>& lignes, QWidget* parent)
    : QWidget(parent)
{
    auto* t = new QLabel(titre);
    t->setObjectName("titrePage");
    auto* s = new QLabel(sousTitre);
    s->setObjectName("sousTitre");

    m_boutons = new QHBoxLayout;
    auto* haut = new QHBoxLayout;
    haut->addWidget(t);
    haut->addStretch();
    haut->addLayout(m_boutons);

    auto* table = new QTableWidget(lignes.size(), colonnes.size());
    table->setHorizontalHeaderLabels(colonnes);
    table->horizontalHeader()->setStretchLastSection(true);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setAlternatingRowColors(true);
    for (int r = 0; r < lignes.size(); ++r)
        for (int c = 0; c < lignes[r].size() && c < colonnes.size(); ++c)
            table->setItem(r, c, new QTableWidgetItem(lignes[r][c]));
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setStretchLastSection(true);

    auto* note = new QLabel("Sprint 3 : données fictives. Les vraies données arrivent aux sprints suivants.");
    note->setObjectName("sousTitre");

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->addLayout(haut);
    l->addWidget(s);
    l->addWidget(table, 1);
    l->addWidget(note);
}

void EcranMaquette::ajouterBouton(const QString& texte, Ecran cible)
{
    auto* b = new QPushButton(texte);
    connect(b, &QPushButton::clicked, this, [this, cible] { emit aller(cible); });
    m_boutons->addWidget(b);
}

// Données fictives reprises des mockups du rapport du sprint 1.
EcranMaquette* creerEcran(Ecran ecran)
{
    EcranMaquette* e = nullptr;
    switch (ecran) {
    case Ecran::Connexion:
        break;
    case Ecran::Projets:
        e = new EcranMaquette("Projets", "Liste des projets (figure 2)",
            { "Code", "Nom du projet", "Gestionnaire", "Statut", "Heures prévues", "Échéance" },
            { { "PRJ-001", "Site Web client", "B. Diasse", "Actif", "120 h", "2026-12-15" },
              { "PRJ-002", "Application mobile", "B. Lô", "En attente", "200 h", "2027-03-31" },
              { "PRJ-003", "Migration serveur", "B. Lô", "Complété", "80 h", "2026-09-30" } });
        e->ajouterBouton("Ouvrir PRJ-001", Ecran::DetailProjet);
        break;
    case Ecran::DetailProjet:
        e = new EcranMaquette("PRJ-001 — Site Web client", "Détail du projet et arbre des tâches (figure 3)",
            { "N°", "Tâche", "Assigné à", "Statut", "Heures estimées" },
            { { "1", "Conception", "—", "Fermée", "30 h" },
              { "1.1", "    Maquettes", "A. Sylla", "Fermée", "15 h" },
              { "1.1.1", "        Écran de connexion", "A. Sylla", "Fermée", "5 h" },
              { "1.2", "    Base de données", "A. Sylla", "En révision", "15 h" },
              { "2", "Développement", "—", "Active", "70 h" },
              { "2.1", "    Interface", "A. Sylla", "Active", "35 h" },
              { "2.2", "    Logique d'affaires", "—", "En attente", "35 h" } });
        e->ajouterBouton("Vue Kanban", Ecran::Kanban);
        e->ajouterBouton("← Projets", Ecran::Projets);
        break;
    case Ecran::Kanban:
        e = new EcranMaquette("PRJ-001 — Kanban", "Tâches par statut (figure 4)",
            { "Active", "En attente", "En révision", "Fermée" },
            { { "Développement", "Logique d'affaires", "Base de données", "Conception" },
              { "Interface", "", "", "Maquettes" },
              { "", "", "", "Écran de connexion" } });
        e->ajouterBouton("← Détail du projet", Ecran::DetailProjet);
        break;
    case Ecran::MesTaches:
        e = new EcranMaquette("Mes tâches", "Tâches qui me sont assignées",
            { "Projet", "Tâche", "Statut", "Estimé", "Passé", "Restant" },
            { { "PRJ-001", "Base de données", "En révision", "15 h", "4 h", "11 h" },
              { "PRJ-001", "Interface", "Active", "35 h", "11 h", "24 h" } });
        e->ajouterBouton("Feuille de temps", Ecran::FeuilleTemps);
        break;
    case Ecran::FeuilleTemps:
        e = new EcranMaquette("Feuille de temps", "Semaine du 16 au 22 novembre 2026 (figure 5)",
            { "Tâche", "Lun", "Mar", "Mer", "Jeu", "Ven", "Total" },
            { { "PRJ-001 · Base de données", "4", "", "", "", "", "4 h" },
              { "PRJ-001 · Interface", "", "6", "5", "", "", "11 h" },
              { "Total", "4", "6", "5", "0", "0", "15 h" } });
        break;
    case Ecran::Approbations:
        e = new EcranMaquette("Approbation des feuilles de temps", "Feuilles soumises (figure 6)",
            { "Employé", "Semaine", "Total", "Statut" },
            { { "A. Sylla", "16 au 22 nov. 2026", "15 h", "Soumise" } });
        break;
    case Ecran::TableauBord:
        e = new EcranMaquette("Tableau de bord — Estimé vs réel", "Heures par projet (figure 7)",
            { "Projet", "Heures estimées", "Heures réelles", "Écart" },
            { { "PRJ-001", "120 h", "15 h", "-105 h" },
              { "PRJ-002", "200 h", "0 h", "-200 h" } });
        break;
    case Ecran::Modeles:
        e = new EcranMaquette("Modèles de projets", "Gabarits (figure 8)",
            { "Nom du modèle", "Tâches", "Créé par" },
            { { "Projet Web standard", "6", "B. Diasse" } });
        break;
    case Ecran::Utilisateurs:
        e = new EcranMaquette("Gestion des utilisateurs", "Comptes (figure 9)",
            { "Nom", "Courriel", "Rôle", "Statut" },
            { { "A. Système", "admin@lag.com", "Administrateur", "Actif" },
              { "B. Diasse", "bdiasse@lag.com", "Gestionnaire", "Actif" },
              { "B. Lô", "blo@lag.com", "Gestionnaire", "Actif" },
              { "A. Sylla", "asylla@lag.com", "Employé", "Actif" },
              { "A. Ben Brahim", "abenbrahim@lag.com", "Employé", "Inactif" } });
        break;
    }
    return e;
}
