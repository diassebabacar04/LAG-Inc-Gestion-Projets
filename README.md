# LAG Inc. — Gestion de projets (sprint 5)

Application de bureau C++ / Qt 6 / MySQL 8 (patron MVC), cours 6GEI505 — UQAC.

Sprint 4 : inscription validée par l'administrateur, création de projet, tâches et sous-tâches, assignation, et Kanban à 5 colonnes avec glisser-déposer, au look GitHub.

Sprint 5 (version finale) : gestion des comptes et du mot de passe, statut et suppression des projets, modification des tâches, gabarits, feuilles de temps, approbation, tableau de bord avec export CSV, et écran « Mes tâches » avec les totaux de l'employé. Toutes les user stories Must, Should et Could sont couvertes (US-30 et US-31 sont Won't).

## 1. Installer la base (Almamy)

Dans un terminal (ou MySQL Workbench > File > Run SQL Script), depuis le dossier du projet :

```
mysql -u root -p < bd/schema.sql
mysql -u root -p < bd/donnees_demo.sql
```

Le premier script supprime puis recrée la base `lag_gestion` : on peut le relancer avant chaque démo.

**Base vierge** (seulement l'administrateur `admin@lag.com` / `123`, sans exemples) : exécuter `bd/schema.sql` puis **`bd/donnees_vierges.sql`** au lieu de `donnees_demo.sql`.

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
| `test_scenario_demo` | Le scénario de démo du sprint 4 |
| `test_sprint5` | Un test par critère des US 03, 05, 09, 11, 14, 16 à 29 (21 cas) |

`capture_ecrans` enregistre une image de chaque écran dans `captures/`.

## 4. Comptes de démo (mot de passe : `Demo123!`)

| Courriel | Rôle | Remarque |
|---|---|---|
| admin@lag.com | Administrateur | Le seul administrateur |
| bdiasse@lag.com | Gestionnaire | Responsable de PRJ-001 |
| blo@lag.com | Gestionnaire | Responsable de PRJ-002 et PRJ-003 |
| asylla@lag.com | Employé | Tâches sur PRJ-001 ; feuilles approuvée, soumise et brouillon |
| fdiop@lag.com | Employé | Tâches sur PRJ-001 et PRJ-002 ; feuilles soumise et rejetée |
| abenbrahim@lag.com | Employé | Compte désactivé |
| kndiaye@lag.com | — | Demande d'inscription en attente |

Données de démo (US-07) : 3 projets (Actif, En attente, Complété), 9 tâches, 7 comptes, 1 gabarit « Projet Web standard », 5 feuilles de temps et **107 h** saisies sur PRJ-001 (budget 120 h). Dans le tableau de bord, « Base de données » et « Interface » sont en rouge, « Tests » est en orange.

## 5. Scénario de démo

### Sprint 4 (environ 5 minutes)

1. **Inscription :** sur l'écran Connexion, cliquer sur « Pas de compte ? Créer un compte » et inscrire *Moussa Traore* (`mtraore@lag.com`). Essayer de se connecter : le message « Compte en attente de validation par l'administrateur » s'affiche.
2. **Validation :** se connecter avec `admin@lag.com`. Dans l'écran Utilisateurs, choisir **Employé** pour Moussa et cliquer sur **Accepter**. On peut aussi montrer **Refuser** sur la demande de Karim.
3. **Projet :** se connecter avec `bdiasse@lag.com`, cliquer sur **+ Nouveau projet**, puis créer `PRJ-004` « Refonte intranet ».
4. **Tâches :** cliquer sur **+ Ajouter une tâche** pour créer « Conception ». Sur sa carte, ouvrir le menu **⋯** et choisir **Ajouter une sous-tâche** pour créer « Maquettes ». Dans le menu **⋯** de « Maquettes », choisir **Assigner un employé** puis Moussa.
5. **Kanban :** glisser des cartes d'une colonne à l'autre. Le bouton **Liste** affiche l'arbre (1, 1.1…).
6. **Employé :** se connecter avec `mtraore@lag.com` et ouvrir PRJ-004. Glisser « Maquettes » jusqu'à **En revue**. Essayer **Terminée** : c'est refusé. Essayer une carte qui ne lui est pas assignée : c'est refusé aussi.
7. **Validation :** se reconnecter avec `bdiasse@lag.com` et glisser « Maquettes » dans **Terminée**.

### Sprint 5 (environ 8 minutes, sur une base de démo fraîche)

1. **Employé — Mes tâches (US-17, US-29) :** se connecter avec `asylla@lag.com`. L'écran d'accueil montre les heures de la semaine et du mois, un graphique par projet, puis ses tâches avec le temps estimé, passé et restant (−5 h en rouge sur « Base de données »). Les tâches terminées sont à part.
2. **Feuille de temps (US-20 à US-23) :** menu **Feuille de temps**. Choisir « Logique d'affaires », 3 h, une note, puis **Enregistrer la saisie** : les totaux changent. Cliquer une case puis **Effacer la saisie** : une confirmation est demandée. La date ne peut pas dépasser aujourd'hui. Cliquer **Soumettre pour approbation** : la feuille devient verrouillée. Avec ◀, montrer la semaine soumise et la semaine approuvée (nom du gestionnaire, date et heure).
3. **Feuille rejetée (US-25) :** se connecter avec `fdiop@lag.com`, Feuille de temps, ◀ deux fois : le commentaire de rejet est en haut en rouge, les jours sans heure sont en orange et la feuille est modifiable.
4. **Approbation (US-24, US-25) :** se connecter avec `bdiasse@lag.com`, menu **Approbations**. **Voir le détail** de A. Sylla, puis **Approuver**. Pour F. Diop, **Refuser** sans commentaire (refusé), puis avec un commentaire.
5. **Tableau de bord (US-26, US-28) :** menu **Tableau de bord**. Tuiles, graphique estimé vs réel, tâches en rouge et en orange, % consommé. Choisir PRJ-001 puis **Exporter en CSV** et ouvrir le fichier dans Excel.
6. **Projet (US-09, US-11, US-13, US-14, US-16, US-27) :** ouvrir PRJ-001. Changer le statut avec la liste, voir la barre « % des tâches terminées ». Sur une carte, menu **⋯** : **Modifier…** (renommer, réestimer), **Retirer l'assignation**, **Supprimer** (confirmation). **Assigner un employé** : l'employé déjà assigné n'est pas dans la liste. **Supprimer le projet** est refusé tant qu'il est Actif.
7. **Gabarits (US-18, US-19) :** dans PRJ-001, **Enregistrer comme gabarit**. Menu **Modèles** : choisir un modèle pour voir l'aperçu de l'arbre, puis **Créer un projet** (nouveau code, nom et dates). **Supprimer** demande deux confirmations : Oui, puis le nom exact du modèle.
8. **Projets (US-09, US-10) :** liste triée par échéance, recherche par code ou nom, filtre par statut, mes projets en gras avec « (moi) », projets complétés dans un tableau à part.
9. **Comptes (US-03, US-05, US-06) :** se connecter avec `admin@lag.com`. **Modifier** un compte (rôle appliqué à la prochaine connexion), **Désactiver** (confirmation, définitif : la connexion est ensuite refusée). Bouton **Mon mot de passe** du menu : ancien mot de passe, nouveau deux fois, au moins 8 caractères avec majuscule, minuscule et symbole.

## 6. Qui possède quels fichiers

| Membre | Fichiers |
|---|---|
| Almamy (BD) | `bd/` |
| Aziz (backend) | `src/modele/`, `src/dao/`, `src/controleur/` |
| Babacar (interface) | `src/vue/` |
| Bamba (intégration et tests) | `CMakeLists.txt`, `config.exemple.ini`, `src/main.cpp`, `src/commun/`, `tests/`, `README.md`, `docs/gestion/` |

## 7. Écarts connus avec le cahier des charges (à noter dans le rapport final)

- **Mots de passe :** ils sont stockés tels quels, sans hachage (ENF-03, US-01 critère 3, US-04 critère 3). Pour corriger, il suffit de changer `src/modele/Securite.cpp`.
- **Statuts des tâches :** il y en a 5, comme GitHub (À faire, Prête, En cours, En revue, Terminée), au lieu des 4 de US-15 et des mockups 3 et 4.
- **Création des comptes :** elle se fait par inscription validée par l'admin, au lieu d'être faite directement par l'admin (US-04).
- **Approbation :** la décision porte sur la feuille entière ; chaque gestionnaire qui a des heures sur ses projets dans la feuille peut la réviser (question ouverte du sprint 1).
- **Terminée = fermée :** une tâche « Terminée » n'accepte plus d'heures (US-21) ; on peut saisir des heures sur une tâche parente si elle est assignée.
- **Gantt (US-27 critère 3) :** non fait, le Kanban est gardé.
