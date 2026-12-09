#include "Role.h"

Role roleDepuisTexte(const QString& nomRole)
{
    if (nomRole == "Administrateur") return Role::Administrateur;
    if (nomRole == "Gestionnaire")   return Role::Gestionnaire;
    return Role::Employe;
}

QString roleVersBd(Role role)
{
    switch (role) {
    case Role::Administrateur: return "Administrateur";
    case Role::Gestionnaire:   return "Gestionnaire";
    case Role::Employe:        return "Employe";
    }
    return "Employe";
}

QString roleEnTexte(Role role)
{
    switch (role) {
    case Role::Administrateur: return "Administrateur";
    case Role::Gestionnaire:   return "Gestionnaire";
    case Role::Employe:        return "Employé";
    }
    return "Employé";
}
