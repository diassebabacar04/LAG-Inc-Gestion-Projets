#pragma once

#include <QList>
#include <QMap>
#include <QString>
#include "../modele/Projet.h"
#include "../modele/Tache.h"
#include "../modele/Utilisateur.h"

enum class ResultatTache {
    Succes, NonAutorise, TitreManquant, HeuresInvalides, ParentInvalide, EmployeInvalide, ErreurBD
};

// Tâches, sous-tâches, assignation et Kanban (US-12, US-13, US-15, US-16, US-27).
// Les droits sont vérifiés ici, même si l'écran cache déjà les boutons (ENF-05).
class TacheControleur {
public:
    // Tâches d'un projet visible par l'utilisateur connecté (vide sinon).
    QList<Tache> lister(int idProjet);

    // Gestionnaire responsable seulement. Nouvelle tâche en « À faire ». Remplit tache.id.
    ResultatTache creer(Tache& tache);

    // Gestionnaire responsable seulement ; l'employé doit être un employé actif.
    ResultatTache assigner(int idTache, int idEmploye);

    // Glisser-déposer d'une carte. Même colonne = rien à faire (Succes).
    ResultatTache changerStatut(int idTache, StatutTache vers);

    // Règle du Kanban :
    //  - le gestionnaire responsable du projet déplace toutes les cartes ;
    //  - un employé déplace seulement SES cartes, jamais vers ou depuis « Terminée » ;
    //  - personne d'autre.
    static bool peutDeplacer(const Utilisateur& u, const Projet& p, const Tache& t, StatutTache vers);

    // Numérotation « 1 », « 1.1 », « 1.1.1 » selon l'ordre de création entre tâches sœurs.
    static QMap<int, QString> numeros(const QList<Tache>& taches);

    static QString message(ResultatTache resultat);
    // Message après un glisser-déposer refusé (plus précis pour « Terminée »).
    static QString messageDeplacement(StatutTache vers, ResultatTache resultat);
};
