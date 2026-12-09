#pragma once

#include <QDate>
#include <QDateTime>
#include <QString>

// Une ligne de la table saisie_heures : des heures d'un jour sur une tâche (US-20).
struct Saisie {
    int id = 0;
    int idFeuille = 0;
    int idTache = 0;
    QDate date;
    double heures = 0;
    QString commentaire;
};

// Une ligne de la table feuille_temps : la semaine d'un employé (US-22, US-24, US-25).
struct FeuilleTemps {
    int id = 0;
    int idEmploye = 0;
    QString nomEmploye;          // "A. Sylla"
    QDate debutSemaine;          // toujours un lundi
    QString statut = "Brouillon";   // Brouillon, Soumise, Approuvee, Rejetee
    QString commentaireRejet;
    QString nomValidateur;       // gestionnaire qui a approuvé ou rejeté
    QDateTime dateDecision;
    double total = 0;            // heures de la semaine

    QDate finSemaine() const { return debutSemaine.addDays(6); }

    // Texte affiché : "Brouillon", "Soumise", "Approuvée", "Rejetée".
    QString statutAffiche() const
    {
        if (statut == "Approuvee") return "Approuvée";
        if (statut == "Rejetee")   return "Rejetée";
        return statut;
    }
};
