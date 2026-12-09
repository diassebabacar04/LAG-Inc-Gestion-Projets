#pragma once

#include <optional>
#include <QList>
#include <QString>
#include "../modele/Projet.h"

// Seul endroit qui lit et écrit la table projet. Requêtes préparées seulement.
class ProjetDao {
public:
    QList<Projet> listerTous();
    // Projets où l'employé est assigné à au moins une tâche.
    QList<Projet> listerPourEmploye(int idEmploye);
    std::optional<Projet> trouver(int id);
    bool codeExiste(const QString& code);
    // Retourne l'id du nouveau projet, 0 si erreur.
    int creer(const Projet& projet);

    // Sprint 5.
    bool changerStatut(int id, const QString& statut);   // Actif, EnAttente, Complete
    bool supprimer(int id);                               // les tâches et heures partent avec (cascade)
    bool lierGabarit(int idProjet, int idModele);

    QString derniereErreur() const { return m_erreur; }

private:
    QList<Projet> lister(const QString& condition, int idParam);
    QString m_erreur;
};
