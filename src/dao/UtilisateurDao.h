#pragma once

#include <optional>
#include <QList>
#include <QString>
#include "../modele/Utilisateur.h"

// Seul endroit qui lit et écrit la table utilisateur. Requêtes préparées seulement (ENF-04).
class UtilisateurDao {
public:
    // Retourne l'utilisateur (même une demande en attente), ou rien.
    std::optional<Utilisateur> trouverParCourriel(const QString& courriel);
    std::optional<Utilisateur> trouver(int id);

    bool courrielExiste(const QString& courriel);

    // Sprint 4 : demande d'inscription (id_role NULL, actif 0). Retourne l'id, 0 si erreur.
    int creerDemande(const QString& nom, const QString& prenom,
                     const QString& courriel, const QString& motDePasse);

    QList<Utilisateur> listerTous();          // comptes validés seulement
    QList<Utilisateur> listerDemandes();      // demandes en attente
    QList<Utilisateur> listerEmployesActifs();

    // Valide une demande : donne le rôle et active le compte.
    bool accepter(int id, Role role);
    // Supprime une demande (seulement si elle est encore en attente).
    bool refuser(int id);

    // Sprint 5 (US-05, US-03).
    bool modifier(int id, const QString& nom, const QString& prenom, const QString& courriel, Role role);
    bool desactiver(int id);
    bool changerMotDePasse(int id, const QString& motDePasse);

    // Vide si tout va bien, sinon le message d'erreur de MySQL.
    QString derniereErreur() const { return m_erreur; }

private:
    QList<Utilisateur> lister(const QString& condition);
    QString m_erreur;
};
