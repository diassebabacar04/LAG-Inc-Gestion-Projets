#pragma once

#include <optional>
#include <QList>
#include <QString>
#include "../modele/Tache.h"

// Seul endroit qui lit et écrit les tables tache et affectation. Requêtes préparées seulement.
class TacheDao {
public:
    QList<Tache> listerParProjet(int idProjet);   // triées par id_tache
    std::optional<Tache> trouver(int idTache);
    int creer(const Tache& tache);                // id de la nouvelle tâche, 0 si erreur
    bool changerStatut(int idTache, StatutTache statut);
    // Un seul employé par tâche : retire l'ancien assigné puis ajoute le nouveau.
    bool assigner(int idTache, int idEmploye);

    // Sprint 5.
    bool modifier(int idTache, const QString& titre, const QString& description, double heures);
    bool supprimer(int idTache);                 // ses sous-tâches partent avec (cascade)
    bool retirerAssignation(int idTache);        // les heures déjà saisies sont gardées
    QList<Tache> listerPourEmploye(int idEmploye);   // ses tâches, tous projets, avec le code du projet

    QString derniereErreur() const { return m_erreur; }

private:
    QList<Tache> lister(const QString& condition, int idParam);
    QString m_erreur;
};
