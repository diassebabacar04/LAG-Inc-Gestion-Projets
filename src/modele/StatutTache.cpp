#include "StatutTache.h"

namespace Statut {

QString versBd(StatutTache s)
{
    switch (s) {
    case StatutTache::AFaire:   return "AFaire";
    case StatutTache::Prete:    return "Prete";
    case StatutTache::EnCours:  return "EnCours";
    case StatutTache::EnRevue:  return "EnRevue";
    case StatutTache::Terminee: return "Terminee";
    }
    return "AFaire";
}

StatutTache depuisBd(const QString& s)
{
    for (StatutTache statut : tous()) {
        if (versBd(statut) == s) return statut;
    }
    return StatutTache::AFaire;
}

QString texte(StatutTache s)
{
    switch (s) {
    case StatutTache::AFaire:   return "À faire";
    case StatutTache::Prete:    return "Prête";
    case StatutTache::EnCours:  return "En cours";
    case StatutTache::EnRevue:  return "En revue";
    case StatutTache::Terminee: return "Terminée";
    }
    return "À faire";
}

QList<StatutTache> tous()
{
    return { StatutTache::AFaire, StatutTache::Prete, StatutTache::EnCours,
             StatutTache::EnRevue, StatutTache::Terminee };
}

}
