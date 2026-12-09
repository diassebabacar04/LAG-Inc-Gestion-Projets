# Sprint 5 — Issues GitHub à créer (une issue parente par membre, des sous-issues par fonctionnalité)

**Comment les créer** (comme au sprint 4).

- Onglet Issues > **New issue** : créer d'abord les 4 issues parentes.
- Dans chaque issue parente : **Create sub-issue** pour chaque sous-issue.
- Si la carte de la user story existe déjà sur le Kanban : **Create sub-issue ▾ > Add existing issue**.
- Pour chaque issue : Assignees = le membre, Labels = `tâche` + priorité (Must, Should, Could), Sprint = **Sprint 5**, Estimate = les points ci-dessous.

| Issue parente | Membre | Points |
|---|---|---|
| Sprint 5 – Base de données | Almamy | 4 |
| Sprint 5 – Backend | Aziz | 16 |
| Sprint 5 – Interface | Babacar | 18 |
| Sprint 5 – Intégration et tests | Bamba | 6 |

---

## 1. Sprint 5 – Base de données (Almamy) · 4 points

```markdown
Préparer la base pour les heures, les feuilles de temps et les gabarits.
User stories : US-07, US-18 à US-26, US-29
Fichiers : bd/schema.sql, bd/donnees_demo.sql
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| BD : saisies d'heures par tâche | 2 | Nouvelle table `saisie_heures` (feuille, tâche, date, heures entre 0 et 24, commentaire de 200 caractères). Une seule saisie par tâche et par jour. Une feuille par employé et par semaine (`UNIQUE`). |
| BD : gabarits | 1 | Nom de gabarit unique ; `projet.id_modele` passe à NULL si le gabarit est supprimé (les projets restent). |
| BD : données de démo du sprint 5 (US-07) | 1 | Gabarit « Projet Web standard » (6 tâches), 5 feuilles (approuvée, 2 soumises, rejetée, brouillon), 21 saisies : des tâches en dépassement (rouge) et à plus de 80 % (orange). |

## 2. Sprint 5 – Backend (Aziz) · 16 points

```markdown
Logique métier de toutes les user stories restantes. Les droits sont vérifiés dans chaque contrôleur (ENF-05).
Fichiers : src/modele/, src/dao/, src/controleur/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Backend : comptes et mot de passe (US-03, US-05) | 2 | `UtilisateurControleur::modifier` (courriel unique, rôle), `desactiver` (définitif). `AuthControleur::changerMotDePasse` : ancien demandé, nouveau 2 fois, différent, 8 caractères avec majuscule, minuscule et symbole. |
| Backend : statut et suppression des projets (US-09, US-11) | 2 | `ProjetControleur::changerStatut` (responsable ou admin), `supprimer` (refusé si Actif). |
| Backend : modifier, supprimer, retirer une tâche (US-14, US-15, US-16, US-17) | 3 | `TacheControleur::modifier`, `supprimer` (avec sous-tâches), `retirerAssignation` (heures gardées), `employesAssignables` (sans l'assigné actuel), `mesTaches`, `totaux` (parent = somme des sous-tâches), `pourcentageTerminees`. L'admin peut déplacer les cartes. |
| Backend : gabarits (US-18, US-19) | 2 | `GabaritDao`, `GabaritControleur` : enregistrer un projet comme gabarit, aperçu, créer un projet à partir d'un gabarit, supprimer avec le nom exact. |
| Backend : saisie des heures et feuilles (US-20 à US-23, US-29) | 4 | `TempsDao`, `TempsControleur` : seulement mes tâches non terminées, pas de date future, 0 à 24 h, commentaire ≤ 200, feuille verrouillée si soumise ou approuvée, soumission, totaux par jour, jours vides, totaux semaine et mois par projet. |
| Backend : approbation et tableau de bord (US-24 à US-28) | 3 | `ApprobationControleur` (feuilles soumises sur mes projets, détail, approuver avec nom et date, rejeter avec commentaire obligatoire). `SuiviControleur` (estimé, réel, écart, rouge/orange, % du budget, export CSV). |

## 3. Sprint 5 – Interface (Babacar) · 18 points

```markdown
Écrans des mockups 5 à 9 et compléments des écrans du sprint 4, au même style GitHub.
Fichiers : src/vue/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Écran : Mes tâches (US-17, US-29) | 3 | Accueil de l'employé : heures de la semaine et du mois, graphique par projet, tâches avec estimé, passé et restant (négatif en rouge), tâches terminées à part. |
| Écran : Feuille de temps (US-20 à US-23, US-25) | 5 | Mockup figure 5 : grille de 7 jours avec totaux, jours vides en orange, navigation ◀ ▶, nouvelle saisie, effacer avec confirmation, soumettre, commentaire de rejet en haut. |
| Écran : Approbations (US-24, US-25) | 2 | Mockup figure 6 : feuilles soumises avec total, Voir le détail, Approuver, Refuser avec commentaire. |
| Écran : Tableau de bord (US-26, US-28) | 3 | Mockup figure 7 : 3 tuiles, graphique estimé vs réel, tableau par projet et tâche en rouge/orange, filtre par projet, Exporter en CSV. |
| Écran : Modèles (US-18, US-19) | 2 | Mockup figure 8 : liste, recherche, aperçu de l'arbre, Créer un projet, Supprimer avec double confirmation. |
| Écrans : compléments projets, tâches et comptes (US-03, US-05, US-06, US-09 à US-11, US-13, US-14, US-16, US-27) | 3 | Liste des projets (recherche, filtre, tri par échéance, complétés à part, « (moi) »). Détail : statut, % terminées, Modifier/Retirer/Supprimer une tâche, Enregistrer comme gabarit, Supprimer le projet. Utilisateurs : Modifier, Désactiver. Bouton « Mon mot de passe ». Toute suppression demande une confirmation. |

## 4. Sprint 5 – Intégration et tests (Bamba) · 6 points

```markdown
Faire compiler la version finale, tester toutes les user stories et préparer la démo finale.
Fichiers : CMakeLists.txt, tests/, README.md, docs/gestion/
```

| Sous-issue | Points | Description à coller |
|---|---|---|
| Intégration : CMake et captures | 2 | Nouveaux fichiers dans `lag_backend` et `lag_vue`, outil `capture_ecrans` (17 images), compilation propre depuis le zip complet. |
| Tests : une vérification par critère (US-03 à US-29) | 3 | Nouvelle suite `test_sprint5` (21 cas), mise à jour de `test_routeur` (accueil employé = Mes tâches) et `test_taches` (l'admin déplace les cartes). `ctest` : 8/8. |
| README et scénario de la démo finale (US-07) | 1 | Scénario du sprint 5 en 9 étapes, comptes de démo, écarts connus. |

---

## Textes des Pull Requests (vers `develop`)

Chaque PR : Reviewers = la personne indiquée, Assignees = soi-même, et mettre la carte en **In review**.

**Almamy — `BD sprint 5 : heures par tâche, feuilles et gabarits`** (relue par Aziz)
```markdown
Schéma et données de démo du sprint 5.
Closes #<BD saisies> #<BD gabarits> #<BD démo sprint 5>
Refs #<Sprint 5 – Base de données>
Comment tester : mysql < bd/schema.sql puis bd/donnees_demo.sql (deux fois de suite : aucune erreur).
Vérifier : SELECT COUNT(*) FROM saisie_heures; → 21
```

**Aziz — `Backend sprint 5 : comptes, gabarits, heures, approbation et suivi`** (relue par Bamba)
```markdown
Closes #<Backend comptes> #<Backend projets> #<Backend tâches> #<Backend gabarits> #<Backend heures> #<Backend approbation et suivi>
Refs #<Sprint 5 – Backend>
Comment tester : ctest -R "test_sprint5|test_taches|test_routeur"
Choix : la décision d'approbation porte sur la feuille entière ; une tâche Terminée n'accepte plus d'heures.
Écart connu : mots de passe sans hachage (ENF-03).
```

**Babacar — `Interface sprint 5 : feuille de temps, approbations, tableau de bord, modèles`** (relue par Aziz)
```markdown
Closes #<Mes tâches> #<Feuille de temps> #<Approbations> #<Tableau de bord> #<Modèles> #<Compléments>
Refs #<Sprint 5 – Interface>
Captures : (glisser les images 8 à 17 du dossier captures/)
Comment tester : asylla@lag.com / Demo123! > Feuille de temps ; bdiasse@lag.com > Approbations et Tableau de bord.
```

**Bamba — `Intégration sprint 5 : CMake, tests et démo finale`** (relue par Almamy, à fusionner **en dernier**)
```markdown
Closes #<Intégration CMake> #<Tests sprint 5> #<README démo finale>
Refs #<Sprint 5 – Intégration et tests>
Résultat : ctest → 8/8 suites OK (test_sprint5 : 21 cas). Scénario de démo dans le README, section 5.
```

Après la dernière fusion : PR `develop` → `main` intitulée **« Version finale (sprint 5) »**, relue par toute l'équipe, puis un tag `v1.0`.

---

## État final des user stories (à mettre dans la colonne **Done** du Kanban)

| US | Titre court | Priorité | Sprint | État |
|---|---|---|---|---|
| US-01 | Connexion et déconnexion | Must | 3-4 | Done (écart : pas de hachage) |
| US-02 | Menus selon le rôle | Must | 3 | Done |
| US-03 | Changer mon mot de passe | Must | 5 | Done |
| US-04 | Créer un compte | Must | 4 | Done (écart : inscription + validation, pas de hachage) |
| US-05 | Modifier, désactiver un compte | Must | 5 | Done |
| US-06 | Confirmation des suppressions | Should | 5 | Done |
| US-07 | Installation avec données de démo | Must | 4-5 | Done |
| US-08 | Créer un projet | Must | 4 | Done |
| US-09 | Statut du projet | Must | 5 | Done |
| US-10 | Liste, tri, filtres, recherche | Must | 4-5 | Done |
| US-11 | Supprimer un projet | Must | 5 | Done |
| US-12 | Ajouter une tâche | Must | 4 | Done |
| US-13 | Sous-tâches sur plusieurs niveaux | Must | 4-5 | Done |
| US-14 | Renommer, réestimer, supprimer une tâche | Should | 5 | Done |
| US-15 | Statut d'une tâche (Kanban) | Must | 4-5 | Done (5 statuts comme GitHub) |
| US-16 | Assigner, retirer | Must | 4-5 | Done |
| US-17 | Mes tâches | Must | 5 | Done |
| US-18 | Gabarit : enregistrer et créer | Must | 5 | Done |
| US-19 | Gabarit : supprimer (double confirmation) | Should | 5 | Done |
| US-20 | Saisir mes heures | Must | 5 | Done |
| US-21 | Pas d'heures sur une tâche terminée | Must | 5 | Done |
| US-22 | Grille de la semaine | Must | 5 | Done |
| US-23 | Modifier, effacer une saisie | Should | 5 | Done |
| US-24 | Approuver les feuilles | Must | 5 | Done |
| US-25 | Rejeter avec commentaire | Should | 5 | Done |
| US-26 | Tableau de bord estimé vs réel | Must | 5 | Done |
| US-27 | Kanban et % terminées | Must | 4-5 | Done (Gantt non fait, critère optionnel) |
| US-28 | Export CSV | Could | 5 | Done |
| US-29 | Mes totaux semaine et mois | Could | 5 | Done |
| US-30 | Application mobile | Won't | — | Hors périmètre (fermer en « not planned ») |
| US-31 | Lien avec la paie | Won't | — | Hors périmètre (fermer en « not planned ») |
