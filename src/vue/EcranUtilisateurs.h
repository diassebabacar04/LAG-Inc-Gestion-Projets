#pragma once
#include <QWidget>

namespace Ui { class EcranUtilisateurs; }

// VUE : Gestion des utilisateurs par l'administrateur (US-04, US-05)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranUtilisateurs.ui).
class EcranUtilisateurs : public QWidget
{
    Q_OBJECT

public:
    explicit EcranUtilisateurs(QWidget *parent = nullptr);
    ~EcranUtilisateurs();

private:
    Ui::EcranUtilisateurs *ui;
};
