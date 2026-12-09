#pragma once

#include <QList>
#include <QString>

// Les 5 colonnes du Kanban, comme GitHub (sprint 4).
enum class StatutTache { AFaire, Prete, EnCours, EnRevue, Terminee };

namespace Statut {
    QString versBd(StatutTache s);           // "AFaire", "Prete", "EnCours", "EnRevue", "Terminee"
    StatutTache depuisBd(const QString& s);  // inconnu -> AFaire
    QString texte(StatutTache s);            // "À faire", "Prête", "En cours", "En revue", "Terminée"
    QList<StatutTache> tous();               // ordre des colonnes
}
