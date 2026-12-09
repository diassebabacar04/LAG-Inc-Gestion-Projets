#pragma once

#include <QString>
#include "StatutTache.h"

// Une ligne de la table tache, avec son assigné (US-12, US-13, US-16).
struct Tache {
    int id = 0;
    int idProjet = 0;
    int idParent = 0;                // 0 = tâche de 1er niveau
    QString titre;
    QString description;
    double heuresEstimees = 0;
    StatutTache statut = StatutTache::AFaire;
    int idAssigne = 0;               // 0 = personne
    QString nomAssigne;              // "A. Sylla"
    QString initialesAssigne;        // "AS"
    QString codeProjet;              // "PRJ-001" (rempli pour « Mes tâches »)
};
