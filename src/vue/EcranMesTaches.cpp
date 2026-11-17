#include "EcranMesTaches.h"
#include "ui_EcranMesTaches.h"
#include <QHeaderView>

EcranMesTaches::EcranMesTaches(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranMesTaches)
{
    ui->setupUi(this);
    ui->tableTaches->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableTachesFermees->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    connect(ui->boutonFeuilleTemps, &QPushButton::clicked, this, [this]() {
        emit navigationDemandee(Ecran::FeuilleTemps);
    });
}

EcranMesTaches::~EcranMesTaches()
{
    delete ui;
}
