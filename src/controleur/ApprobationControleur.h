#pragma once

#include <QList>
#include <QString>
#include "TempsControleur.h"

enum class ResultatApprobation { Succes, NonAutorise, CommentaireManquant, ErreurBD };

// Révision des feuilles de temps par le gestionnaire (US-24, US-25).
// Hypothèse du sprint 1 : la décision porte sur la feuille entière.
class ApprobationControleur {
public:
    // Feuilles soumises qui ont des heures sur mes projets, avec le total de l'employé (US-24 crit 1).
    QList<FeuilleTemps> aReviser();

    // Détail par tâche et par jour d'une feuille à réviser (US-24 crit 2).
    QList<LigneFeuille> detail(int idFeuille);

    // Enregistre mon nom, la date et l'heure ; la feuille est ensuite verrouillée (US-24 crit 3 et 4).
    ResultatApprobation approuver(int idFeuille);

    // Commentaire obligatoire ; la feuille redevient modifiable par l'employé (US-25).
    ResultatApprobation rejeter(int idFeuille, const QString& commentaire);

    static QString message(ResultatApprobation resultat);

private:
    bool aReviserContient(int idFeuille);
};
