# Sprint 4 — Intégration par Bamba et confirmation à l'équipe

Issues du sprint : Sprint 4 – Base de données, Sprint 4 – Backend, Sprint 4 – Interface, Sprint 4 – Intégration et tests (+ #52, #53, #54).  
User stories visées : US-01, US-04, US-08, US-10, US-12, US-13, US-15, US-16, US-27.

## 1. Ce que chaque membre pousse

Chacun crée sa branche **depuis `develop`**, extrait **son** zip à la racine du projet, vérifie avec `git status` que seuls **ses** dossiers ont changé, puis fait commit, push et une Pull Request vers `develop`.

| Ordre | Membre | Zip | Dossiers (et rien d'autre) | Branche | Issue | Relu par |
|---|---|---|---|---|---|---|
| 1 | Almamy | `Almamy_BD_sprint4.zip` | `bd/` | `feature/sprint4-bd` | Sprint 4 – Base de données | Aziz |
| 2 | Aziz | `Aziz_Backend_sprint4.zip` | `src/modele/`, `src/dao/`, `src/controleur/`, `docs/superpowers/` | `feature/sprint4-backend` | Sprint 4 – Backend (#52, #53) | Bamba |
| 3 | Babacar | `Babacar_Interface_sprint4.zip` | `src/vue/` | `feature/sprint4-interface` | Sprint 4 – Interface (#54) | Aziz |
| 4 | Bamba | `Bamba_Integration_sprint4.zip` | `CMakeLists.txt`, `config.exemple.ini`, `.gitignore`, `README.md`, `src/main.cpp`, `src/commun/`, `tests/`, `docs/gestion/` | `feature/sprint4-integration` | Sprint 4 – Intégration et tests | Almamy |

```
git checkout develop
git pull
git checkout -b <branche du tableau>
(extraire son zip à la racine, accepter de remplacer)
git status
git add <ses dossiers>
git commit -m "<issue> Sprint 4 : <résumé>"
git push -u origin <branche>
```

Dans la PR : titre clair, `Closes <issues>` dans la description, le relecteur du tableau dans **Reviewers**, soi-même dans **Assignees**, et la carte passe en **In review**. Le relecteur compile, teste, commente, puis clique **Approve**.

## 2. Ordre des fusions (Bamba donne le tour)

Toujours dans cet ordre : **BD → Backend → Interface → Intégration (Bamba en dernier)**. Après l'**Approve** du relecteur, l'auteur clique **Merge**, seulement quand c'est son tour. Bamba annonce le tour par un commentaire dans la PR : « À toi de fusionner ».

Pourquoi Bamba en dernier : son `CMakeLists.txt` liste les fichiers de tout le monde. Le projet complet compile donc seulement quand les 4 parties sont dans `develop`.

## 3. Ce que Bamba vérifie après chaque fusion

Après chaque PR fusionnée : `git checkout develop` puis `git pull`.

| Après la PR de | Vérification |
|---|---|
| Almamy (BD) | Workbench : `schema.sql` puis `donnees_demo.sql`, deux fois de suite. Puis `schema.sql` + `donnees_vierges.sql` : un seul compte (admin). |
| Aziz (backend) | Seuls `src/modele/`, `src/dao/`, `src/controleur/`, `docs/superpowers/` ont changé (Files changed). |
| Babacar (interface) | Seul `src/vue/` a changé ; captures du Kanban dans la PR. |
| Bamba (intégration) | Compilation complète, tests et scénario de démo : section 4. |

Si une PR touche le dossier d'un autre membre : Bamba ne fusionne pas et écrit un commentaire « Request changes ».

## 4. Vérification complète (après la 4ᵉ fusion)

1. `git checkout develop`, `git pull`, puis **supprimer le dossier `build/`** (compilation propre).
2. MySQL Workbench : `bd/schema.sql` puis `bd/donnees_demo.sql` (**Run Script**), sans erreur.
3. Qt Creator : ouvrir `CMakeLists.txt`, kit MinGW 64 bits, **Configurer**, **Ctrl+B** : 0 erreur.
4. Copier `config.ini` (avec le mot de passe MySQL) à côté de `lag_app.exe`.
5. Tests : `ctest --test-dir build` (avec `LAG_TEST_UTILISATEUR` et `LAG_TEST_MDP`) → **7/7 (`test_bd`, `test_routeur`, `test_inscription`, `test_projets`, `test_taches`, `test_kanban_vue`, `test_scenario_demo`)**.
6. Scénario de démo (README, section 5), cible **lag_app**, bouton ▶ :
   - Créer un compte depuis l'écran Connexion, puis le valider avec `admin@lag.com` (choix du rôle)
   - `bdiasse@lag.com` : + Nouveau projet, ajouter une tâche et une sous-tâche, assigner `asylla`
   - Kanban : glisser une carte d'une colonne à l'autre (5 colonnes)
   - `asylla@lag.com` : déplacer sa tâche jusqu'à « En revue » ; `bdiasse` la met dans « Terminée »
7. Prendre 2 ou 3 captures (écran d'accueil, résultat de `ctest`).

## 5. Comment Bamba confirme à l'équipe (trace GitHub)

**a) Commentaire de confirmation** dans l'issue **Sprint 4 – Intégration et tests** (copier, remplir, publier) :

```markdown
## ✅ Intégration du sprint 4 terminée

`develop` au commit `<7 premiers caractères du dernier commit>` après les 4 PR : #<BD> #<Backend> #<Interface> #<Intégration>

| Vérification | Résultat |
|---|---|
| Scripts SQL (schema + démo) | OK |
| Compilation Qt Creator (Windows 11, MinGW) | OK, 0 erreur |
| Tests `ctest` | 7/7 OK |
| Scénario de démo (README §5) | OK |

User stories vérifiées : US-01, US-04, US-08, US-10, US-12, US-13, US-15, US-16, US-27
Captures : (glisser les images ici)

@Almamy1999 @Ahziz20033 @diassebabacar04 : intégration OK, faites `git pull` sur `develop`.
```

**b) Les cartes du Kanban** : sur chaque user story vérifiée, cocher les critères d'acceptation, commenter « Vérifié par Bamba le JJ/MM » et mettre la carte dans **Done**. Une user story pas complètement vérifiée reste ouverte pour le sprint suivant.

**c) Fin de sprint** : Bamba ouvre la PR `develop` → `main` intitulée **« Fin du sprint 4 »**. Aziz (Scrum Master) la fusionne après la revue de sprint, puis crée la release **`sprint-4`** (onglet Releases > Draft a new release > tag `sprint-4` sur `main`).

**d) S'il y a un problème** : Bamba n'écrit pas « OK ». Il crée une issue `bug` assignée au propriétaire du fichier, puis publie ce commentaire :

```markdown
## ❌ Intégration du sprint 4 bloquée

Étape qui échoue : (compilation / tests / démo)
Message d'erreur : (copier ici)
Fichier en cause : (chemin) — propriétaire : @<login>
Issue de correction : #<numéro>
```

Le propriétaire corrige sur une nouvelle branche `fix/<numéro>-<sujet>` et ouvre une PR. Bamba refait la section 4, puis publie le commentaire ✅.
