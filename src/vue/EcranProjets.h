#pragma once
#include <QWidget>
#include "../controleur/Routeur.h"   // pour l'enum Ecran (contrat d'Aziz)

namespace Ui { class EcranProjets; }

// VUE : liste des projets (US-08, US-10)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranProjets.ui).
class EcranProjets : public QWidget
{
    Q_OBJECT

public:
    explicit EcranProjets(QWidget *parent = nullptr);
    ~EcranProjets();

signals:
    // Demande à FenetrePrincipale d'afficher un autre écran.
    // FenetrePrincipale vérifie les droits avec le Routeur avant d'afficher.
    void navigationDemandee(Ecran ecran);

private:
    Ui::EcranProjets *ui;
};
