#include "EcranKanban.h"
#include "ui_EcranKanban.h"

EcranKanban::EcranKanban(QWidget *parent)
    : QWidget(parent), ui(new Ui::EcranKanban)
{
    ui->setupUi(this);

    connect(ui->boutonRetourDetail, &QPushButton::clicked, this, [this]() {
        emit navigationDemandee(Ecran::DetailProjet);
    });
}

EcranKanban::~EcranKanban()
{
    delete ui;
}
