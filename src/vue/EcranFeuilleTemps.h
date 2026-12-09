#pragma once
#include <QWidget>

namespace Ui { class EcranFeuilleTemps; }

// VUE : Feuille de temps de l'employé (US-20, US-22)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranFeuilleTemps.ui).
class EcranFeuilleTemps : public QWidget
{
    Q_OBJECT

public:
    explicit EcranFeuilleTemps(QWidget *parent = nullptr);
    ~EcranFeuilleTemps();

private:
    Ui::EcranFeuilleTemps *ui;
};
