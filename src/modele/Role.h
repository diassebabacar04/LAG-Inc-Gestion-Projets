#pragma once

#include <QString>

// Les 3 rôles de l'application (cahier des charges, US-02).
enum class Role { Administrateur, Gestionnaire, Employe };

// Valeur de la table role (colonne nom_role) -> Role.
// "Administrateur", "Gestionnaire" ou "Employe". Inconnu -> Employe (le moins de droits).
Role roleDepuisTexte(const QString& nomRole);

// Role -> valeur stockée en BD : "Administrateur", "Gestionnaire", "Employe".
QString roleVersBd(Role role);

// Role -> texte affiché à l'écran : "Administrateur", "Gestionnaire", "Employé".
QString roleEnTexte(Role role);
