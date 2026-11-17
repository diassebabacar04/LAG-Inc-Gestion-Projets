#include "EcranUtilisateurs.h"
#include "ui_EcranUtilisateurs.h"
#include <QHeaderView>

EcranUtilisateurs::EcranUtilisateurs(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranUtilisateurs)
{
    ui->setupUi(this);   // crée les éléments dessinés dans le fichier .ui

    // Les colonnes se partagent toute la largeur du tableau
    ui->tableUtilisateurs->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

EcranUtilisateurs::~EcranUtilisateurs()
{
    delete ui;
}
