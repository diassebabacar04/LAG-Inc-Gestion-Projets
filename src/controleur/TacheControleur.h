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

    // Sprint 5 (US-14) : renommer, réestimer, supprimer (avec ses sous-tâches). Gestionnaire responsable.
    ResultatTache modifier(int idTache, const QString& titre, const QString& description, double heures);
    ResultatTache supprimer(int idTache);

    // Sprint 5 (US-16) : retirer l'assigné ; ses heures passées restent.
    ResultatTache retirerAssignation(int idTache);
    // Employés actifs, sans celui déjà assigné à la tâche.
    QList<Utilisateur> employesAssignables(int idTache);

    // Sprint 5 (US-17) : les tâches assignées à l'employé connecté, tous projets confondus.
    QList<Tache> mesTaches();

    // Glisser-déposer d'une carte. Même colonne = rien à faire (Succes).
    ResultatTache changerStatut(int idTache, StatutTache vers);

    // Règle du Kanban :
    //  - le gestionnaire responsable du projet et l'administrateur déplacent toutes les cartes ;
    //  - un employé déplace seulement SES cartes, jamais vers ou depuis « Terminée » ;
    //  - personne d'autre.
    static bool peutDeplacer(const Utilisateur& u, const Projet& p, const Tache& t, StatutTache vers);

    // Numérotation « 1 », « 1.1 », « 1.1.1 » selon l'ordre de création entre tâches sœurs.
    static QMap<int, QString> numeros(const QList<Tache>& taches);

    // US-13 : heures d'une tâche = ses propres heures si elle n'a pas d'enfant,
    // sinon la somme des heures de ses sous-tâches.
    static QMap<int, double> totaux(const QList<Tache>& taches);

    // US-27 : pourcentage (0 à 100) des tâches terminées du projet.
    static int pourcentageTerminees(const QList<Tache>& taches);

    static QString message(ResultatTache resultat);
    // Message après un glisser-déposer refusé (plus précis pour « Terminée »).
    static QString messageDeplacement(StatutTache vers, ResultatTache resultat);
};
