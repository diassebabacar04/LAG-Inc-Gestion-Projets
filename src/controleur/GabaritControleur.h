#pragma once

#include <QList>
#include <QString>
#include "ProjetControleur.h"
#include "../modele/Gabarit.h"

enum class ResultatGabarit { Succes, NonAutorise, NomManquant, NomDejaUtilise, NomDifferent, ProjetVide, ErreurBD };

// Gabarits de projet (US-18, US-19). Réservé aux gestionnaires.
class GabaritControleur {
public:
    QList<Gabarit> lister();
    QList<TacheGabarit> apercu(int idModele);   // arborescence affichée avant la création (US-18)

    // Enregistre l'arborescence des tâches d'un projet comme gabarit (gestionnaire responsable).
    ResultatGabarit enregistrerProjet(int idProjet, const QString& nom);

    // Crée un nouveau projet (code, nom, dates propres) avec les tâches du gabarit.
    // Le gabarit d'origine reste inchangé. Remplit projet.id.
    ResultatProjet creerProjet(int idModele, Projet& projet);

    // Double confirmation : l'écran demande d'abord « Oui », puis le nom exact (nomTape).
    // Les projets déjà créés depuis ce gabarit ne sont pas touchés.
    ResultatGabarit supprimer(int idModele, const QString& nomTape);

    static QString message(ResultatGabarit resultat);

private:
    static bool estGestionnaire();
};
