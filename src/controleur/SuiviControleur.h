#pragma once

#include <QList>
#include <QString>

// Une ligne du tableau de bord : un projet ou une de ses tâches (US-26).
struct LigneSuivi {
    enum class Alerte { Aucune, Orange, Rouge };

    bool estProjet = false;
    int niveau = 0;              // 0 = projet, 1 = tâche, 2 = sous-tâche, ...
    QString codeProjet;
    QString nom;                 // nom du projet, ou « 1.2 Titre » pour une tâche
    double estimees = 0;         // projet : heures prévues ; tâche : estimation (somme des enfants)
    double reelles = 0;          // heures saisies (sous-tâches comprises)
    double ecart() const { return reelles - estimees; }
    int pourcentage() const { return estimees > 0 ? qRound(reelles * 100.0 / estimees) : 0; }
    Alerte alerte = Alerte::Aucune;
};

// Tableau de bord des heures prévues et réelles (US-26) et export CSV (US-28).
class SuiviControleur {
public:
    // Gestionnaire : ses projets. Administrateur : tous. Employé : rien.
    QList<LigneSuivi> tableau();

    // Rouge : dépassement. Orange : plus de 80 % de l'estimation.
    static LigneSuivi::Alerte alerte(double estimees, double reelles);

    // Mêmes colonnes que le tableau (US-28 crit 2), séparateur « ; » pour Excel en français.
    static QString versCsv(const QList<LigneSuivi>& lignes);
    // codeProjet vide : tous les projets du tableau ; sinon ce projet seulement.
    bool exporterCsv(const QString& chemin, const QString& codeProjet = "");
};
