#pragma once
#include <QWidget>
#include "../controleur/Routeur.h"   // pour l'enum Ecran (contrat d'Aziz)

namespace Ui { class EcranKanban; }

// VUE : vue Kanban de l'avancement d'un projet (US-27)
// Sprint 3 : données fictives seulement (elles sont écrites dans EcranKanban.ui).
class EcranKanban : public QWidget
{
    Q_OBJECT

public:
    explicit EcranKanban(QWidget *parent = nullptr);
    ~EcranKanban();

signals:
    // Demande à FenetrePrincipale d'afficher un autre écran.
    // FenetrePrincipale vérifie les droits avec le Routeur avant d'afficher.
    void navigationDemandee(Ecran ecran);

private:
    Ui::EcranKanban *ui;
};
