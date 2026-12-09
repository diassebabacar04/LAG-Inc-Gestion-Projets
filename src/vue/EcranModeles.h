#pragma once

#include <QList>
#include <QWidget>
#include "modele/Gabarit.h"

class QLineEdit;
class QTableWidget;
class QTreeWidget;

// Modèles (gabarits) de projets (mockup figure 8, US-18 et US-19).
class EcranModeles : public QWidget {
    Q_OBJECT
public:
    explicit EcranModeles(QWidget* parent = nullptr);
    void recharger();

signals:
    void projetChoisi(int idProjet);

private:
    void filtrer();
    void apercu(int idModele);
    void creerProjet(const Gabarit& g);
    void supprimer(const Gabarit& g);

    QList<Gabarit> m_gabarits;
    QLineEdit* m_recherche;
    QTableWidget* m_table;
    QTreeWidget* m_apercu;
};
