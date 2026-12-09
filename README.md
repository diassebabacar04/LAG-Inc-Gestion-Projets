# LAG Inc. — Gestion de projets (sprint 3)

Application de bureau C++ / Qt 6 / MySQL 8 (patron MVC), cours 6GEI505 — UQAC.

Sprint 3 : l'application s'ouvre sous Windows 11 et se connecte à MySQL. Un compte de démo se connecte, arrive sur l'écran d'accueil de son rôle et passe d'un écran permis à l'autre par le menu. Tous les écrans des mockups existent, avec des données fictives (sauf la connexion). User stories : US-01, US-02, US-07.

## 1. Installer la base (Almamy, #46)

Dans MySQL Workbench (File > Run SQL Script, ou coller le script puis **Run Script**), depuis le dossier du projet :

```
mysql -u root -p < bd/schema.sql
mysql -u root -p < bd/donnees_demo.sql
```

`schema.sql` supprime puis recrée la base `lag_gestion` (10 tables) : on peut le relancer avant chaque démo.

## 2. Compiler et lancer (Bamba, #47)

1. Ouvrir `CMakeLists.txt` dans **Qt Creator** (Accueil > Ouvrir…), kit **Qt 6 MinGW 64 bits**, puis **Configurer le projet**.
2. Compiler (**Ctrl+B**), choisir la cible **lag_app**.
3. Copier `config.exemple.ini` en **`config.ini`** à côté de `lag_app.exe` et y mettre le mot de passe MySQL.
4. Lancer avec **▶** (Ctrl+R).
5. **Pilote MySQL sous Windows** : si « Driver not loaded » apparaît, copier `libmysql.dll` (dossier `lib` de MySQL Server) à côté de `lag_app.exe`.

## 3. Tests (Bamba)

Les tests recréent une base séparée **`lag_test`** : `lag_gestion` reste intacte.

```
set LAG_TEST_UTILISATEUR=root
set LAG_TEST_MDP=votre_mot_de_passe
ctest --test-dir build
```

| Test | Ce qu'il vérifie |
|---|---|
| `test_liaison_bd` | Les 6 cas du plan : connexion ouverte, admin trouvé, employé connecté, compte inactif refusé, mauvais mot de passe, courriel inconnu (+ script rejouable) |
| `test_routeur` (Aziz) | Écran d'accueil et écrans permis pour les 3 rôles |

## 4. Comptes de démo (mot de passe : `Demo123!`)

| Courriel | Rôle | Écran d'accueil | Boutons du menu |
|---|---|---|---|
| admin@lag.com | Administrateur | Utilisateurs | Projets, Tableau de bord, Utilisateurs |
| bdiasse@lag.com | Gestionnaire | Projets | Projets, Modèles, Approbations, Tableau de bord |
| blo@lag.com | Gestionnaire | Projets | Idem |
| asylla@lag.com | Employé | Mes tâches | Mes tâches, Feuille de temps |
| abenbrahim@lag.com | Employé (inactif) | — | Connexion refusée |

## 5. Scénario de démo (3 minutes)

1. `abenbrahim@lag.com` : « Courriel ou mot de passe invalide. » (compte inactif, US-01).
2. `admin@lag.com` : arrive sur **Utilisateurs**, 3 boutons dans le menu (US-02).
3. Déconnexion, puis `bdiasse@lag.com` : arrive sur **Projets**. **Ouvrir PRJ-001** > **Vue Kanban** > retour.
4. Déconnexion, puis `asylla@lag.com` : arrive sur **Mes tâches**, seulement 2 boutons.

## 6. Qui possède quels fichiers

| Membre | Fichiers |
|---|---|
| Almamy (BD, #46) | `bd/` |
| Aziz (backend, #44) | `src/modele/`, `src/dao/`, `src/controleur/`, `tests/test_routeur.cpp` |
| Babacar (interface, #45) | `src/vue/` |
| Bamba (intégration et tests, #47) | `CMakeLists.txt`, `config.exemple.ini`, `.gitignore`, `.github/`, `README.md`, `src/main.cpp`, `src/commun/`, `tests/BdTest.h`, `tests/test_liaison_bd.cpp`, `docs/gestion/` |

## 7. Écarts connus

- Mots de passe stockés tels quels, sans hachage (ENF-03, US-01 critère 3).
- Une branche par issue de couche au lieu d'une par user story.
