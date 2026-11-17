#pragma once
#include <QWidget>

namespace Ui { class EcranTableauBord; }

// VUE : Tableau de bord estimé vs réel (US-26)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranTableauBord.ui).
class EcranTableauBord : public QWidget
{
    Q_OBJECT

public:
    explicit EcranTableauBord(QWidget *parent = nullptr);
    ~EcranTableauBord();

private:
    Ui::EcranTableauBord *ui;
};
