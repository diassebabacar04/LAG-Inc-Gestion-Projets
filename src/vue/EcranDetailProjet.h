#pragma once
#include <QWidget>
#include "../controleur/Routeur.h"   // pour l'enum Ecran (contrat d'Aziz)

namespace Ui { class EcranDetailProjet; }

// VUE : détail d'un projet avec ses tâches et sous-tâches (US-12, US-13)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranDetailProjet.ui).
class EcranDetailProjet : public QWidget
{
    Q_OBJECT

public:
    explicit EcranDetailProjet(QWidget *parent = nullptr);
    ~EcranDetailProjet();

signals:
    // Demande à FenetrePrincipale d'afficher un autre écran.
    // FenetrePrincipale vérifie les droits avec le Routeur avant d'afficher.
    void navigationDemandee(Ecran ecran);

private:
    Ui::EcranDetailProjet *ui;
};
