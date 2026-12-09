#pragma once
#include <QWidget>

namespace Ui { class EcranModeles; }

// VUE : Modèles (gabarits) de projets (US-18, US-19)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranModeles.ui).
class EcranModeles : public QWidget
{
    Q_OBJECT

public:
    explicit EcranModeles(QWidget *parent = nullptr);
    ~EcranModeles();

private:
    Ui::EcranModeles *ui;
};
