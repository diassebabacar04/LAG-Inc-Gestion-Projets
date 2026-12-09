#include "EcranProjets.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "controleur/ProjetControleur.h"
#include "controleur/Session.h"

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

    m_table = new QTableWidget(0, 6);
    m_table->setHorizontalHeaderLabels({ "Code", "Nom du projet", "Gestionnaire", "Statut", "Heures prévues", "Échéance" });
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->hide();
    m_table->verticalHeader()->setDefaultSectionSize(34);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setShowGrid(false);
    m_table->setAlternatingRowColors(true);
    m_table->setCursor(Qt::PointingHandCursor);

    auto* aide = new QLabel("Double-cliquez sur un projet pour ouvrir ses tâches (liste ou Kanban).");
    aide->setObjectName("sousTitre");

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(12);
    l->addLayout(haut);
    l->addWidget(m_table, 1);
    l->addWidget(aide);

    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int ligne, int) {
        emit projetChoisi(m_table->item(ligne, 0)->data(Qt::UserRole).toInt());
    });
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

    const QList<Projet> projets = ProjetControleur().lister();
    m_table->setRowCount(projets.size());
    for (int i = 0; i < projets.size(); ++i) {
        const Projet& p = projets.at(i);
        auto* code = new QTableWidgetItem(p.code);
        code->setData(Qt::UserRole, p.id);
        QFont gras = code->font();
        gras.setBold(ProjetControleur::estResponsable(p));   // mes projets en gras (US-10)
        code->setFont(gras);
        m_table->setItem(i, 0, code);
        m_table->setItem(i, 1, new QTableWidgetItem(p.nom));
        m_table->setItem(i, 2, new QTableWidgetItem(p.nomGestionnaire));
        auto* statut = new QTableWidgetItem(p.statutAffiche());
        statut->setForeground(QColor(p.statut == "Actif" ? "#1a7f37" : p.statut == "EnAttente" ? "#9a6700" : "#59636e"));
        m_table->setItem(i, 3, statut);
        m_table->setItem(i, 4, new QTableWidgetItem(QString::number(p.heuresPrevues, 'g', 6) + " h"));
        m_table->setItem(i, 5, new QTableWidgetItem(p.dateFin.toString("yyyy-MM-dd")));
    }
    m_table->resizeColumnsToContents();
    m_table->setColumnWidth(1, qMax(m_table->columnWidth(1), 240));
    m_table->horizontalHeader()->setStretchLastSection(true);
}
