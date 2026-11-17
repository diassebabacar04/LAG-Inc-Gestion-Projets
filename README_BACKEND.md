# Backend — Sprint 3 (#44, Aziz)

Connexion d'un utilisateur et navigation selon le rôle (US-01, US-02).
Version simple : le mot de passe est comparé tel quel, sans hachage.

## Fichiers

| Fichier | Rôle |
| --- | --- |
| `src/modele/Role.h/.cpp` | Les 3 rôles, conversion depuis la colonne `role.nom_role` |
| `src/modele/Utilisateur.h` | Une ligne de la table `utilisateur` |
| `src/modele/Securite.h/.cpp` | Vérification du mot de passe (simple, à sécuriser plus tard) |
| `src/dao/UtilisateurDao.h/.cpp` | Lit un utilisateur par courriel (requête préparée) |
| `src/controleur/Session.h/.cpp` | L'utilisateur connecté |
| `src/controleur/AuthControleur.h/.cpp` | `connecter`, `deconnecter`, message d'erreur à afficher |
| `src/controleur/Routeur.h/.cpp` | Écrans permis par rôle, menu, titres des mockups |
| `tests/test_routeur.cpp` | 7 tests du Routeur (sans base de données) |

## Pour Bamba (CMakeLists.txt)

Ajouter ces fichiers au projet. Ils ont besoin de `Qt6::Core` et `Qt6::Sql`,
et de `src/commun/BaseDeDonnees.h` (ton fichier).

```cmake
set(BACKEND_SOURCES
    src/modele/Role.cpp
    src/modele/Securite.cpp
    src/dao/UtilisateurDao.cpp
    src/controleur/Session.cpp
    src/controleur/AuthControleur.cpp
    src/controleur/Routeur.cpp
)

add_executable(test_routeur tests/test_routeur.cpp ${BACKEND_SOURCES} src/commun/BaseDeDonnees.cpp)
target_link_libraries(test_routeur Qt6::Core Qt6::Sql Qt6::Test)
```

## Pour Almamy (donnees_demo.sql)

Pour le sprint 3, la colonne `mot_de_passe_hash` contient le mot de passe tel quel :
`Demo123!` pour les 5 comptes de démo. `role.nom_role` = `Administrateur`, `Gestionnaire`, `Employe`.

## Pour Babacar (écrans)

```cpp
#include "controleur/AuthControleur.h"
#include "controleur/Routeur.h"
#include "controleur/Session.h"

// Bouton "Se connecter" de l'écran Connexion
AuthControleur auth;
ResultatConnexion r = auth.connecter(ui->courriel->text(), ui->motDePasse->text());
if (r == ResultatConnexion::Succes) {
    Role role = Session::instance().utilisateur().role;
    construireMenu(Routeur::menu(role));        // un bouton par écran, texte = Routeur::titre(e)
    afficher(Routeur::ecranAccueil(role));
} else {
    ui->message->setText(AuthControleur::message(r));
}

// Avant d'afficher un écran
void FenetrePrincipale::afficher(Ecran e)
{
    if (!Routeur::peutAccederMaintenant(e)) return;
    setWindowTitle(Routeur::titreFenetre(e));   // "LAG Inc. — Projets"
    // ... changer la page du QStackedWidget
}

// Bouton "Déconnexion"
AuthControleur().deconnecter();
afficher(Ecran::Connexion);
```

## Table des droits

| Écran | Admin | Gestionnaire | Employé |
| --- | --- | --- | --- |
| Utilisateurs | accueil | — | — |
| Projets, Détail du projet, Kanban | oui | oui (Projets = accueil) | — |
| Modèles, Approbations | — | oui | — |
| Tableau de bord | oui | oui | — |
| Mes tâches | — | — | accueil |
| Feuille de temps | — | à confirmer (PO) | oui |
