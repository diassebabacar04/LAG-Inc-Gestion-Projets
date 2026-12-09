#include "EcranApprobations.h"
#include "ui_EcranApprobations.h"
#include <QHeaderView>

EcranApprobations::EcranApprobations(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranApprobations)
{
    ui->setupUi(this);   // crée les éléments dessinés dans le fichier .ui

    // Les colonnes se partagent toute la largeur du tableau
    ui->tableFeuilles->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

EcranApprobations::~EcranApprobations()
{
    delete ui;
}
