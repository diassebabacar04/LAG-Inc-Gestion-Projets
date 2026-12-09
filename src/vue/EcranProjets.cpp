#include "EcranProjets.h"

#include <algorithm>
#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "controleur/ProjetControleur.h"
#include "controleur/Session.h"

namespace {

QTableWidget* tableauProjets()
{
    auto* t = new QTableWidget(0, 6);
    t->setHorizontalHeaderLabels({ "Code", "Nom du projet", "Gestionnaire", "Statut", "Heures prévues", "Échéance" });
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    t->horizontalHeader()->setStretchLastSection(true);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(34);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setShowGrid(false);
    t->setAlternatingRowColors(true);
    t->setCursor(Qt::PointingHandCursor);
    return t;
}

}

EcranProjets::EcranProjets(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    auto* titre = new QLabel("Projets");
    titre->setObjectName("titrePage");
    m_nouveau = new QPushButton("+ Nouveau projet");
    m_nouveau->setObjectName("primaire");

    auto* haut = new QHBoxLayout;
    haut->addWidget(titre);
    haut->addStretch();
    haut->addWidget(m_nouveau);

    // Recherche par code ou nom, filtre par statut (US-10).
    m_recherche = new QLineEdit;
    m_recherche->setPlaceholderText("Rechercher par code ou nom…");
    m_recherche->setClearButtonEnabled(true);
    m_filtre = new QComboBox;
    m_filtre->addItem("Tous les statuts", "");
    m_filtre->addItem("Actif", "Actif");
    m_filtre->addItem("En attente", "EnAttente");
    auto* filtres = new QHBoxLayout;
    filtres->addWidget(m_recherche, 1);
    filtres->addWidget(m_filtre);

    m_table = tableauProjets();
    m_titreCompletes = new QLabel("Projets complétés");
    m_titreCompletes->setStyleSheet("font-size: 12pt; font-weight: 600;");
    m_completes = tableauProjets();
    m_completes->setMaximumHeight(160);

    auto* aide = new QLabel("Triés par échéance. En gras : mes projets. Double-cliquez sur un projet pour ouvrir ses tâches.");
    aide->setObjectName("sousTitre");

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addLayout(haut);
    l->addLayout(filtres);
    l->addWidget(m_table, 1);
    l->addWidget(m_titreCompletes);
    l->addWidget(m_completes);
    l->addWidget(aide);

    for (QTableWidget* t : { m_table, m_completes }) {
        connect(t, &QTableWidget::cellDoubleClicked, this, [this, t](int ligne, int) {
            emit projetChoisi(t->item(ligne, 0)->data(Qt::UserRole).toInt());
        });
    }
    connect(m_recherche, &QLineEdit::textChanged, this, &EcranProjets::filtrer);
    connect(m_filtre, &QComboBox::currentIndexChanged, this, &EcranProjets::filtrer);
    connect(m_nouveau, &QPushButton::clicked, this, [this] {
        DialogProjet d(this);
        if (d.exec() == QDialog::Accepted) {
            recharger();
            emit projetChoisi(d.idProjetCree());
        }
    });
}

void EcranProjets::recharger()
{
    const Session& s = Session::instance();
    m_nouveau->setVisible(s.estConnecte() && s.utilisateur().role == Role::Gestionnaire);

    m_tous = ProjetControleur().lister();
    std::sort(m_tous.begin(), m_tous.end(), [](const Projet& a, const Projet& b) { return a.dateFin < b.dateFin; });
    filtrer();
}

void EcranProjets::filtrer()
{
    const QString texte = m_recherche->text().trimmed();
    const QString statut = m_filtre->currentData().toString();

    QList<Projet> encours, completes;
    for (const Projet& p : m_tous) {
        if (!texte.isEmpty() && !p.code.contains(texte, Qt::CaseInsensitive)
            && !p.nom.contains(texte, Qt::CaseInsensitive)) continue;
        if (p.statut == "Complete") { completes.append(p); continue; }   // colonne distincte (US-09 crit 3)
        if (!statut.isEmpty() && p.statut != statut) continue;
        encours.append(p);
    }
    remplir(m_table, encours);
    remplir(m_completes, completes);
    m_titreCompletes->setText(QString("Projets complétés (%1)").arg(completes.size()));
}

void EcranProjets::remplir(QTableWidget* table, const QList<Projet>& projets)
{
    table->setRowCount(projets.size());
    for (int i = 0; i < projets.size(); ++i) {
        const Projet& p = projets.at(i);
        const bool mien = ProjetControleur::estResponsable(p);
        auto* code = new QTableWidgetItem(p.code);
        code->setData(Qt::UserRole, p.id);
        QFont gras = code->font();
        gras.setBold(mien);   // mes projets en gras (US-10 crit 3)
        code->setFont(gras);
        table->setItem(i, 0, code);
        table->setItem(i, 1, new QTableWidgetItem(p.nom));
        table->setItem(i, 2, new QTableWidgetItem(p.nomGestionnaire + (mien ? "  (moi)" : "")));
        auto* statut = new QTableWidgetItem(p.statutAffiche());
        statut->setForeground(QColor(p.statut == "Actif" ? "#1a7f37" : p.statut == "EnAttente" ? "#9a6700" : "#59636e"));
        table->setItem(i, 3, statut);
        table->setItem(i, 4, new QTableWidgetItem(QString::number(p.heuresPrevues, 'g', 6) + " h"));
        table->setItem(i, 5, new QTableWidgetItem(p.dateFin.toString("yyyy-MM-dd")));
    }
    table->resizeColumnsToContents();
    table->setColumnWidth(1, qMax(table->columnWidth(1), 240));
    table->horizontalHeader()->setStretchLastSection(true);
}
