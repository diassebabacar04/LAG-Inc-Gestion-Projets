#pragma once

#include <QWidget>

class QLabel;
class QTableWidget;

// Écran Utilisateurs de l'administrateur (mockup figure 9) :
// demandes d'inscription en attente (sprint 4) + liste des comptes.
class EcranUtilisateurs : public QWidget {
    Q_OBJECT
public:
    explicit EcranUtilisateurs(QWidget* parent = nullptr);
    void recharger();

private:
    QLabel* m_titreDemandes;
    QLabel* m_aucuneDemande;
    QTableWidget* m_demandes;
    QTableWidget* m_comptes;
};
