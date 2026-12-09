#pragma once

#include <QWidget>

class QLabel;
class QTableWidget;

// Approbation des feuilles de temps (mockup figure 6, US-24 et US-25).
class EcranApprobations : public QWidget {
    Q_OBJECT
public:
    explicit EcranApprobations(QWidget* parent = nullptr);
    void recharger();

private:
    void voir(int idFeuille);
    void approuver(int idFeuille);
    void refuser(int idFeuille);

    QLabel* m_aucune;
    QTableWidget* m_table;
};
