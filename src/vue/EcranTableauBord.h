#pragma once

#include <QList>
#include <QWidget>
#include "controleur/SuiviControleur.h"

class GraphiqueBarres;
class QComboBox;
class QLabel;
class QTableWidget;

// Tableau de bord estimé vs réel (mockup figure 7, US-26) et export CSV (US-28).
class EcranTableauBord : public QWidget {
    Q_OBJECT
public:
    explicit EcranTableauBord(QWidget* parent = nullptr);
    void recharger();

private:
    void afficher();
    void exporter();

    QList<LigneSuivi> m_lignes;
    QComboBox* m_projet;
    QLabel *m_estimees, *m_reelles, *m_depassements;
    GraphiqueBarres* m_graphique;
    QTableWidget* m_table;
};
