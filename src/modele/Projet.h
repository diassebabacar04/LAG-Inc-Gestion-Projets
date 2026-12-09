#pragma once

#include <QDate>
#include <QString>

// Une ligne de la table projet (US-08).
struct Projet {
    int id = 0;
    int idGestionnaire = 0;
    QString nomGestionnaire;      // "B. Diasse"
    QString code;                 // "PRJ-001", unique
    QString nom;
    QString description;
    double heuresPrevues = 0;
    QDate dateDebut;
    QDate dateFin;
    QString statut = "Actif";     // valeur BD : Actif, EnAttente, Complete

    // Texte affiché : "Actif", "En attente", "Complété".
    QString statutAffiche() const
    {
        if (statut == "EnAttente") return "En attente";
        if (statut == "Complete")  return "Complété";
        return "Actif";
    }
};
