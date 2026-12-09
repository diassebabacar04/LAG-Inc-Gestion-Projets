#include "EcranModeles.h"
#include "ui_EcranModeles.h"
#include <QHeaderView>

EcranModeles::EcranModeles(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranModeles)
{
    ui->setupUi(this);   // crée les éléments dessinés dans le fichier .ui

    // Les colonnes se partagent toute la largeur du tableau
    ui->tableModeles->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

EcranModeles::~EcranModeles()
{
    delete ui;
}
