#pragma once
#include <QWidget>

namespace Ui { class EcranApprobations; }

// VUE : Approbation des feuilles de temps par le gestionnaire (US-24, US-25)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranApprobations.ui).
class EcranApprobations : public QWidget
{
    Q_OBJECT

public:
    explicit EcranApprobations(QWidget *parent = nullptr);
    ~EcranApprobations();

private:
    Ui::EcranApprobations *ui;
};
