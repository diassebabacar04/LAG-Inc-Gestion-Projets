#include "EcranFeuilleTemps.h"
#include "ui_EcranFeuilleTemps.h"
#include <QHeaderView>

EcranFeuilleTemps::EcranFeuilleTemps(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranFeuilleTemps)
{
    ui->setupUi(this);   // crée les éléments dessinés dans le fichier .ui

    // La 1re colonne (nom de la tâche) prend la place libre, les autres s'ajustent à leur contenu
    ui->tableHeures->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableHeures->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
}

EcranFeuilleTemps::~EcranFeuilleTemps()
{
    delete ui;
}
