#include "EcranDetailProjet.h"
#include "ui_EcranDetailProjet.h"
#include <QHeaderView>

EcranDetailProjet::EcranDetailProjet(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranDetailProjet)
{
    ui->setupUi(this);

    // Arbre des tâches : tout déplié, la colonne « Tâche » prend la place libre
    ui->arbreTaches->expandAll();
    ui->arbreTaches->header()->setStretchLastSection(false);
    ui->arbreTaches->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->arbreTaches->header()->setSectionResizeMode(0, QHeaderView::Stretch);

    connect(ui->boutonRetourProjets, &QPushButton::clicked, this, [this]() {
        emit navigationDemandee(Ecran::Projets);
    });
    connect(ui->boutonKanban, &QPushButton::clicked, this, [this]() {
        emit navigationDemandee(Ecran::Kanban);
    });
}

EcranDetailProjet::~EcranDetailProjet()
{
    delete ui;
}
