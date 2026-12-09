#pragma once

#include <QString>

// Un gabarit de projet (tables modele_projet et modele_tache), US-18 et US-19.
struct Gabarit {
    int id = 0;
    QString nom;
    QString description;
    int nbTaches = 0;
};

struct TacheGabarit {
    int id = 0;
    int idParent = 0;        // 0 = tâche de 1er niveau
    QString titre;
    double heuresEstimees = 0;
};
