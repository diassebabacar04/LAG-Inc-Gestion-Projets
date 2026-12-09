# Sprint 4 — Issues GitHub à créer (une issue parente par membre, des sous-issues par fonctionnalité)

**Comment les créer.**

- Onglet Issues > **New issue** : créer d'abord les 4 issues parentes.
- Dans chaque issue parente : **Create sub-issue** pour chaque sous-issue.
- Les issues #52, #53 et #54, qui existent déjà, s'ajoutent avec **Create sub-issue ▾ > Add existing issue**.
- Pour chaque issue : Assignees = le membre, Labels = `tâche` + `Must`, Sprint = **Sprint 4**, Estimate = les points ci-dessous.

| Issue parente | Membre | Points |
|---|---|---|
| Sprint 4 – Base de données | Almamy | 3 |
| Sprint 4 – Backend | Aziz | 11 |
| Sprint 4 – Interface | Babacar | 13 |
| Sprint 4 – Intégration et tests | Bamba | 7 |

---

## 1. Sprint 4 – Base de données (Almamy) · 3 points

```markdown
Préparer la base pour l'inscription et le Kanban à 5 colonnes.
User stories : US-01, US-04 (modifiées), US-12, US-13, US-15
Fichiers : bd/schema.sql, bd/donnees_demo.sql
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| BD : demandes d'inscription | 1 | `utilisateur.id_role` peut être NULL. Une demande = `id_role NULL` et `actif = 0`. Un seul admin dans les données de démo. |
| BD : 5 statuts de tâche et données de démo | 2 | `tache.statut` ∈ AFaire, Prete, EnCours, EnRevue, Terminee (CHECK). Les tâches de PRJ-001 sont réparties dans les 5 statuts, avec une demande en attente (Karim). |

## 2. Sprint 4 – Backend (Aziz) · 11 points

```markdown
Logique métier du sprint 4 : inscription, projets, tâches et règles du Kanban.
Fichiers : src/modele/, src/dao/, src/controleur/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Backend : inscription et validation par l'admin | 3 | `AuthControleur::inscrire`, réponse `EnAttente` à la connexion, `UtilisateurControleur` (accepter avec choix du rôle, refuser). Tests : `test_inscription`. |
| Backend : création et liste des projets | 3 | `ProjetControleur::creer` (code unique, fin après début, heures ≥ 0, le créateur est responsable), liste selon le rôle. Tests : `test_projets`. |
| **#52** création de tâche au projet (existante) | 3 | `TacheControleur::creer`, sous-tâches sur plusieurs niveaux, numérotation 1.1.1. Tests : `test_taches`. |
| **#53** assignation des employés aux tâches (existante) | 2 | Un seul employé actif par tâche. Règle du Kanban : l'employé déplace ses tâches jusqu'à « En revue », seul le gestionnaire met « Terminée ». |

## 3. Sprint 4 – Interface (Babacar) · 13 points

```markdown
Écrans du sprint 4, au style GitHub.
Fichiers : src/vue/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Écran : inscription et demandes (admin) | 3 | Lien « Créer un compte » sur l'écran Connexion. Écran Utilisateurs : demandes en attente avec le choix du rôle, Accepter et Refuser. |
| Écran : projets et nouveau projet | 2 | Tableau des projets, bouton « + Nouveau projet » (gestionnaire), double-clic pour ouvrir le projet. |
| **#54** visualisation des tâches dans un projet (existante) | 8 | Détail du projet : vue **Liste** en arbre et vue **Kanban** à 5 colonnes comme GitHub. Glisser-déposer, menu ⋯ (sous-tâche, assigner, déplacer). |

## 4. Sprint 4 – Intégration et tests (Bamba) · 7 points

```markdown
Faire compiler l'ensemble, tester et préparer la démo.
Fichiers : CMakeLists.txt, config.exemple.ini, .gitignore, src/main.cpp, src/commun/, tests/, README.md, docs/gestion/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Intégration : CMake, connexion BD, outil de test | 2 | Bibliothèques `lag_backend` et `lag_vue`, `BaseDeDonnees` (config.ini), `BdTest` (base `lag_test`). |
| Tests de bout en bout et démo | 5 | 7 suites `ctest` dont `test_kanban_vue` et `test_scenario_demo`, captures d'écran, README (installation, comptes, scénario de démo). |

---

## Textes des Pull Requests (vers `develop`)

Chaque PR : Reviewers = la personne indiquée, Assignees = soi-même, et mettre la carte en **In review**.

**Almamy — `#46 BD sprint 4 : demandes d'inscription et 5 statuts`** (relue par Aziz)
```markdown
Schéma et données de démo du sprint 4.
Closes #<BD demandes> #<BD statuts>
Refs #<Sprint 4 – Base de données>
Comment tester : mysql < bd/schema.sql puis bd/donnees_demo.sql (deux fois de suite : aucune erreur).
```

**Aziz — `Backend sprint 4 : inscription, projets, tâches et règles du Kanban`** (relue par Bamba)
```markdown
Closes #<Backend inscription> #<Backend projets> #52 #53
Refs #<Sprint 4 – Backend>
Comment tester : ctest -R "test_inscription|test_projets|test_taches|test_routeur"
Écart connu : mots de passe sans hachage (ENF-03), à corriger dans Securite.cpp.
```

**Babacar — `Interface sprint 4 : inscription, projets, Kanban GitHub`** (relue par Aziz)
```markdown
Closes #<Écran inscription> #<Écran projets> #54
Refs #<Sprint 4 – Interface>
Captures : (glisser les images du dossier captures/)
Comment tester : bdiasse@lag.com / Demo123! > PRJ-001 > Kanban, glisser une carte.
```

**Bamba — `Intégration sprint 4 : CMake, tests et démo`** (relue par Almamy, à fusionner **en dernier**)
```markdown
Closes #<Intégration CMake> #<Tests et démo>
Refs #<Sprint 4 – Intégration et tests>
Résultat : ctest → 7/7 suites OK. Scénario de démo dans le README.
```
