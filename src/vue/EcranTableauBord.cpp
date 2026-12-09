#include "EcranTableauBord.h"
#include "ui_EcranTableauBord.h"
#include <QHeaderView>

EcranTableauBord::EcranTableauBord(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranTableauBord)
{
    ui->setupUi(this);   // crée les éléments dessinés dans le fichier .ui

    // Les colonnes se partagent toute la largeur du tableau
    ui->tableSuivi->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

EcranTableauBord::~EcranTableauBord()
{
    delete ui;
}
