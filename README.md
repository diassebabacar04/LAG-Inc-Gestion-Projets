# LAG Inc. — Gestion de projets (sprint 4)

Application de bureau C++ / Qt 6 / MySQL 8 (patron MVC), cours 6GEI505 — UQAC.

Sprint 4 : inscription validée par l'administrateur, création de projet, tâches et sous-tâches, assignation, et Kanban à 5 colonnes avec glisser-déposer, au look GitHub.

## 1. Installer la base (Almamy)

Dans un terminal (ou MySQL Workbench > File > Run SQL Script), depuis le dossier du projet :

```
mysql -u root -p < bd/schema.sql
mysql -u root -p < bd/donnees_demo.sql
```

Le premier script supprime puis recrée la base `lag_gestion` : on peut le relancer avant chaque démo.

**Base vierge** (seulement l'administrateur `admin@lag.com` / `Demo123!`, sans exemples) : exécuter `bd/schema.sql` puis **`bd/donnees_vierges.sql`** au lieu de `donnees_demo.sql`.

## 2. Compiler et lancer (Bamba)

1. Ouvrir `CMakeLists.txt` dans **Qt Creator** (kit Qt 6, MSVC ou MinGW 64 bits).
2. Compiler la cible **lag_app**.
3. Copier `config.exemple.ini` en **`config.ini`** à côté de `lag_app.exe`, puis y mettre le mot de passe MySQL.
4. **Pilote MySQL sous Windows** : si le message « Driver not loaded » apparaît, copier `libmysql.dll` (dossier `lib` de MySQL Server ou MySQL Connector/C) à côté de `lag_app.exe`. Le pilote `qsqlmysql.dll` doit aussi être présent dans `plugins/sqldrivers` de Qt.

## 3. Tests (Bamba)

Les tests recréent une base séparée **`lag_test`**, ce qui laisse `lag_gestion` intacte.

```
set LAG_TEST_UTILISATEUR=root
set LAG_TEST_MDP=votre_mot_de_passe
ctest --test-dir build
```

| Test | Ce qu'il vérifie |
|---|---|
| `test_bd` | Scripts rejouables, un seul admin, une demande en attente, 5 statuts |
| `test_routeur` | Écrans permis par rôle |
| `test_inscription` | Inscription, compte en attente, acceptation ou refus par l'admin |
| `test_projets` | Création de projet (code unique, dates, heures), visibilité par rôle |
| `test_taches` | Tâches, sous-tâches, numérotation 1.1.1, assignation, règles du Kanban |
| `test_kanban_vue` | Dépôt d'une carte dans une colonne : statut changé et tableau rechargé |
| `test_scenario_demo` | Le scénario de démo complet ci-dessous |

`capture_ecrans` enregistre une image de chaque écran dans `captures/`.

## 4. Comptes de démo (mot de passe : `Demo123!`)

| Courriel | Rôle | Remarque |
|---|---|---|
| admin@lag.com | Administrateur | Le seul administrateur |
| bdiasse@lag.com | Gestionnaire | Responsable de PRJ-001 |
| blo@lag.com | Gestionnaire | Responsable de PRJ-002 et PRJ-003 |
| asylla@lag.com | Employé | Tâches sur PRJ-001 |
| fdiop@lag.com | Employé | Tâches sur PRJ-001 et PRJ-002 |
| abenbrahim@lag.com | Employé | Compte désactivé |
| kndiaye@lag.com | — | Demande d'inscription en attente |

## 5. Scénario de démo (environ 5 minutes)

1. **Inscription :** sur l'écran Connexion, cliquer sur « Pas de compte ? Créer un compte » et inscrire *Moussa Traore* (`mtraore@lag.com`). Essayer de se connecter : le message « Compte en attente de validation par l'administrateur » s'affiche.
2. **Validation :** se connecter avec `admin@lag.com`. Dans l'écran Utilisateurs, choisir **Employé** pour Moussa et cliquer sur **Accepter**. On peut aussi montrer **Refuser** sur la demande de Karim.
3. **Projet :** se connecter avec `bdiasse@lag.com`, cliquer sur **+ Nouveau projet**, puis créer `PRJ-004` « Refonte intranet ».
4. **Tâches :** cliquer sur **+ Ajouter une tâche** pour créer « Conception ». Sur sa carte, ouvrir le menu **⋯** et choisir **Ajouter une sous-tâche** pour créer « Maquettes ». Dans le menu **⋯** de « Maquettes », choisir **Assigner un employé** puis Moussa.
5. **Kanban :** glisser des cartes d'une colonne à l'autre. Le bouton **Liste** affiche l'arbre (1, 1.1…).
6. **Employé :** se connecter avec `mtraore@lag.com` et ouvrir PRJ-004. Glisser « Maquettes » jusqu'à **En revue**. Essayer **Terminée** : c'est refusé. Essayer une carte qui ne lui est pas assignée : c'est refusé aussi.
7. **Validation :** se reconnecter avec `bdiasse@lag.com` et glisser « Maquettes » dans **Terminée**.

## 6. Qui possède quels fichiers

| Membre | Fichiers |
|---|---|
| Almamy (BD) | `bd/` |
| Aziz (backend) | `src/modele/`, `src/dao/`, `src/controleur/` |
| Babacar (interface) | `src/vue/` |
| Bamba (intégration et tests) | `CMakeLists.txt`, `config.exemple.ini`, `src/main.cpp`, `src/commun/`, `tests/`, `README.md`, `docs/gestion/` |

## 7. Écarts connus avec le cahier des charges (à noter dans le rapport du sprint 4)

- **Mots de passe :** ils sont stockés tels quels, sans hachage (ENF-03, US-01 critère 3, US-04 critère 3). Pour corriger, il suffit de changer `src/modele/Securite.cpp`.
- **Statuts des tâches :** il y en a 5, comme GitHub (À faire, Prête, En cours, En revue, Terminée), au lieu des 4 de US-15 et des mockups 3 et 4.
- **Création des comptes :** elle se fait par inscription validée par l'admin, au lieu d'être faite directement par l'admin (US-04).
