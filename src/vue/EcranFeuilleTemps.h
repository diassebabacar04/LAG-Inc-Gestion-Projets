#pragma once

#include <QDate>
#include <QWidget>
#include "controleur/TempsControleur.h"

class GrilleSemaine;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;

// Feuille de temps de l'employé (mockup figure 5) : grille de la semaine, nouvelle saisie,
// soumission pour approbation (US-20 à US-23, US-25 crit 3).
class EcranFeuilleTemps : public QWidget {
    Q_OBJECT
public:
    explicit EcranFeuilleTemps(QWidget* parent = nullptr);
    void recharger();
    void allerA(const QDate& jour);

private:
    void enregistrer();
    void effacer();
    void soumettre();
    void celluleChoisie(int ligne, int colonne);

    QDate m_lundi;
    FeuilleTemps m_feuille;
    QList<LigneFeuille> m_lignes;

    QLabel *m_employe, *m_semaine, *m_rejet, *m_statut;
    QPushButton *m_precedente, *m_suivante, *m_enregistrer, *m_effacer, *m_soumettre;
    GrilleSemaine* m_grille;
    QComboBox* m_tache;
    QDateEdit* m_date;
    QDoubleSpinBox* m_heures;
    QLineEdit* m_note;
    QLabel* m_message;
};
