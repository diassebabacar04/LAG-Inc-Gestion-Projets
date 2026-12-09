#pragma once

#include <QList>
#include <QWidget>
#include "modele/Projet.h"

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

// Liste des projets (mockup figure 2) + « + Nouveau projet » pour le gestionnaire.
// Sprint 5 : recherche, filtre par statut, tri par échéance, projets complétés à part (US-09, US-10).
class EcranProjets : public QWidget {
    Q_OBJECT
public:
    explicit EcranProjets(QWidget* parent = nullptr);
    void recharger();

signals:
    void projetChoisi(int idProjet);

private:
    void filtrer();
    void remplir(QTableWidget* table, const QList<Projet>& projets);

    QList<Projet> m_tous;
    QLineEdit* m_recherche;
    QComboBox* m_filtre;
    QTableWidget* m_table;
    QLabel* m_titreCompletes;
    QTableWidget* m_completes;
    QPushButton* m_nouveau;
};
