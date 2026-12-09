#pragma once

#include <QDate>
#include <QTableWidget>
#include "controleur/TempsControleur.h"

// Grille de la semaine (mockup figure 5) : les tâches en lignes, les 7 jours en colonnes,
// les totaux par jour et de la semaine (US-22). Lecture seule : la saisie se fait sous la grille.
class GrilleSemaine : public QTableWidget {
    Q_OBJECT
public:
    explicit GrilleSemaine(QWidget* parent = nullptr);

    // feuilleOuverte : la feuille est modifiable (Brouillon ou Rejetée).
    void afficher(const QDate& lundi, const QList<LigneFeuille>& lignes, bool feuilleOuverte,
                  const QDate& aujourdhui = QDate::currentDate());

    // Pour la cellule (ligne, colonne) : la tâche et le jour (0 / date invalide sinon).
    int idTache(int ligne) const;
    QDate jour(int colonne) const;

private:
    QDate m_lundi;
};
