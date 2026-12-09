#pragma once

#include <optional>
#include <QList>
#include <QString>
#include "../modele/Projet.h"

enum class ResultatProjet {
    Succes, NonAutorise, ChampsManquants, CodeDejaUtilise, DatesInvalides, HeuresInvalides,
    ProjetActif, StatutInvalide, ErreurBD
};

// Projets (US-08, US-10). Les droits sont vérifiés ici, même si l'écran cache déjà les boutons (ENF-05).
class ProjetControleur {
public:
    // Admin et gestionnaire : tous les projets. Employé : ceux où il a une tâche.
    QList<Projet> lister();

    // Le projet s'il est visible par l'utilisateur connecté, sinon rien.
    std::optional<Projet> ouvrir(int idProjet);

    // Seul un gestionnaire crée un projet ; il en devient le responsable. Remplit projet.id.
    ResultatProjet creer(Projet& projet);

    // true si l'utilisateur connecté est le gestionnaire responsable du projet.
    static bool estResponsable(const Projet& projet);

    // US-09 : seuls le gestionnaire responsable et l'administrateur changent le statut.
    // Le code du projet, lui, ne change jamais après la création.
    static bool peutModifier(const Projet& projet);
    ResultatProjet changerStatut(int idProjet, const QString& statut);   // Actif, EnAttente, Complete

    // US-11 : un projet Actif ne peut pas être supprimé (la confirmation est demandée par l'écran).
    ResultatProjet supprimer(int idProjet);

    static QString message(ResultatProjet resultat);
};
