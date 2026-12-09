#pragma once

#include <QWidget>

class GraphiqueBarres;
class QLabel;
class QTableWidget;

// Écran d'accueil de l'employé (onglet « Mes tâches » de la figure 5) :
// totaux de la semaine et du mois + graphique par projet (US-29), puis ses tâches (US-17).
class EcranMesTaches : public QWidget {
    Q_OBJECT
public:
    explicit EcranMesTaches(QWidget* parent = nullptr);
    void recharger();

signals:
    void projetChoisi(int idProjet);

private:
    QLabel *m_semaine, *m_mois, *m_titreTerminees;
    GraphiqueBarres* m_graphique;
    QTableWidget *m_enCours, *m_terminees;
};
