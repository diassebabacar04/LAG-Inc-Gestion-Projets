#pragma once
#include <QWidget>
#include "../controleur/Routeur.h"   // pour l'enum Ecran (contrat d'Aziz)

namespace Ui { class EcranMesTaches; }

// VUE : tâches assignées à l'employé connecté (US-17)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranMesTaches.ui).
class EcranMesTaches : public QWidget
{
    Q_OBJECT

public:
    explicit EcranMesTaches(QWidget *parent = nullptr);
    ~EcranMesTaches();

signals:
    // Demande à FenetrePrincipale d'afficher un autre écran.
    // FenetrePrincipale vérifie les droits avec le Routeur avant d'afficher.
    void navigationDemandee(Ecran ecran);

private:
    Ui::EcranMesTaches *ui;
};
