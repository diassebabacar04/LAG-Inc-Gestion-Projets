#include "EcranProjets.h"
#include "ui_EcranProjets.h"
#include <QHeaderView>

EcranProjets::EcranProjets(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranProjets)
{
    ui->setupUi(this);
    ui->tableProjets->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // « Ouvrir le projet » ou double-clic sur une ligne : on demande l'écran Détail du projet.
    // [this]() { ... } est une petite fonction sans nom (lambda) exécutée lors du clic.
    connect(ui->boutonOuvrirProjet, &QPushButton::clicked, this, [this]() {
        emit navigationDemandee(Ecran::DetailProjet);
    });
    connect(ui->tableProjets, &QTableWidget::cellDoubleClicked, this, [this]() {
        emit navigationDemandee(Ecran::DetailProjet);
    });
}

EcranProjets::~EcranProjets()
{
    delete ui;
}
