#pragma once

#include <optional>
#include <QList>
#include <QString>
#include "../modele/Projet.h"

enum class ResultatProjet {
    Succes, NonAutorise, ChampsManquants, CodeDejaUtilise, DatesInvalides, HeuresInvalides, ErreurBD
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

    static QString message(ResultatProjet resultat);
};
