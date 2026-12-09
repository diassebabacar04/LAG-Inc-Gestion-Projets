# Sprint 3 — Intégration par Bamba et confirmation à l'équipe

Issues du sprint : #44 Backend, #45 Frontend, #46 Base de données, #47 Test.  
User stories visées : US-01 (#1), US-02 (#2), US-07 (#7).

## 1. Ce que chaque membre pousse

Chacun crée sa branche **depuis `develop`**, extrait **son** zip à la racine du projet, vérifie avec `git status` que seuls **ses** dossiers ont changé, puis fait commit, push et une Pull Request vers `develop`.

| Ordre | Membre | Zip | Dossiers (et rien d'autre) | Branche | Issue | Relu par |
|---|---|---|---|---|---|---|
| 1 | Almamy | `Almamy_BD_sprint3.zip` | `bd/` | `feature/46-base-de-donnees` | #46 | Aziz |
| 2 | Aziz | `Aziz_Backend_sprint3.zip` | `src/modele/`, `src/dao/`, `src/controleur/`, `tests/test_routeur.cpp` | `feature/44-backend-navigation` | #44 | Bamba |
| 3 | Babacar | `Babacar_Interface_sprint3.zip` | `src/vue/` | `feature/45-frontend-ecrans` | #45 | Aziz |
| 4 | Bamba | `Bamba_Integration_sprint3.zip` | `CMakeLists.txt`, `config.exemple.ini`, `.gitignore`, `.github/`, `README.md`, `src/main.cpp`, `src/commun/`, `tests/BdTest.h`, `tests/test_liaison_bd.cpp`, `docs/gestion/` | `feature/47-tests-liaison` | #47 | Almamy |

```
git checkout develop
git pull
git checkout -b <branche du tableau>
(extraire son zip à la racine, accepter de remplacer)
git status
git add <ses dossiers>
git commit -m "<issue> Sprint 3 : <résumé>"
git push -u origin <branche>
```

Dans la PR : titre clair, `Closes <issues>` dans la description, le relecteur du tableau dans **Reviewers**, soi-même dans **Assignees**, et la carte passe en **In review**. Le relecteur compile, teste, commente, puis clique **Approve**.

> Au sprint 3, la PR d'Aziz (#48) est déjà fusionnée sur GitHub. Si une partie est déjà dans `develop`, Bamba compare simplement les fichiers du zip avec ceux de `develop` et passe à la partie suivante.

## 2. Ordre des fusions (Bamba donne le tour)

Toujours dans cet ordre : **BD → Backend → Interface → Intégration (Bamba en dernier)**. Après l'**Approve** du relecteur, l'auteur clique **Merge**, seulement quand c'est son tour. Bamba annonce le tour par un commentaire dans la PR : « À toi de fusionner ».

Pourquoi Bamba en dernier : son `CMakeLists.txt` liste les fichiers de tout le monde. Le projet complet compile donc seulement quand les 4 parties sont dans `develop`.

## 3. Ce que Bamba vérifie après chaque fusion

Après chaque PR fusionnée : `git checkout develop` puis `git pull`.

| Après la PR de | Vérification |
|---|---|
| Almamy (BD) | Dans Workbench : `schema.sql` puis `donnees_demo.sql`, **deux fois de suite**, sans erreur. `SELECT COUNT(*) FROM utilisateur;` donne 5. |
| Aziz (backend) | Vérifier dans **Files changed** que seuls `src/modele/`, `src/dao/`, `src/controleur/` et `tests/test_routeur.cpp` ont changé. |
| Babacar (interface) | Vérifier que seul `src/vue/` a changé et que la PR contient une capture de chaque écran. |
| Bamba (intégration) | Compilation complète, tests et scénario de démo : section 4. |

Si une PR touche le dossier d'un autre membre : Bamba ne fusionne pas et écrit un commentaire « Request changes ».

## 4. Vérification complète (après la 4ᵉ fusion)

1. `git checkout develop`, `git pull`, puis **supprimer le dossier `build/`** (compilation propre).
2. MySQL Workbench : `bd/schema.sql` puis `bd/donnees_demo.sql` (**Run Script**), sans erreur.
3. Qt Creator : ouvrir `CMakeLists.txt`, kit MinGW 64 bits, **Configurer**, **Ctrl+B** : 0 erreur.
4. Copier `config.ini` (avec le mot de passe MySQL) à côté de `lag_app.exe`.
5. Tests : `ctest --test-dir build` (avec `LAG_TEST_UTILISATEUR` et `LAG_TEST_MDP`) → **2/2 (`test_liaison_bd`, `test_routeur`)**.
6. Scénario de démo (README, section 5), cible **lag_app**, bouton ▶ :
   - `abenbrahim@lag.com` / `Demo123!` : « Courriel ou mot de passe invalide. » (compte inactif)
   - `admin@lag.com` : arrive sur **Utilisateurs**, menu Projets, Tableau de bord, Utilisateurs
   - `bdiasse@lag.com` : arrive sur **Projets** ; Ouvrir PRJ-001 > Vue Kanban > retour
   - `asylla@lag.com` : arrive sur **Mes tâches**, seulement 2 boutons (Mes tâches, Feuille de temps)
7. Prendre 2 ou 3 captures (écran d'accueil, résultat de `ctest`).

## 5. Comment Bamba confirme à l'équipe (trace GitHub)

**a) Commentaire de confirmation** dans l'issue **#47** (copier, remplir, publier) :

```markdown
## ✅ Intégration du sprint 3 terminée

`develop` au commit `<7 premiers caractères du dernier commit>` après les 4 PR : #<BD> #<Backend> #<Interface> #<Intégration>

| Vérification | Résultat |
|---|---|
| Scripts SQL (schema + démo) | OK |
| Compilation Qt Creator (Windows 11, MinGW) | OK, 0 erreur |
| Tests `ctest` | 2/2 OK |
| Scénario de démo (README §5) | OK |

User stories vérifiées : US-01 (#1), US-02 (#2), US-07 (#7)
Captures : (glisser les images ici)

@Almamy1999 @Ahziz20033 @diassebabacar04 : intégration OK, faites `git pull` sur `develop`.
```

**b) Les cartes du Kanban** : sur chaque user story vérifiée, cocher les critères d'acceptation, commenter « Vérifié par Bamba le JJ/MM » et mettre la carte dans **Done**. Une user story pas complètement vérifiée reste ouverte pour le sprint suivant.

**c) Fin de sprint** : Bamba ouvre la PR `develop` → `main` intitulée **« Fin du sprint 3 »**. Aziz (Scrum Master) la fusionne après la revue de sprint, puis crée la release **`sprint-3`** (onglet Releases > Draft a new release > tag `sprint-3` sur `main`).

**d) S'il y a un problème** : Bamba n'écrit pas « OK ». Il crée une issue `bug` assignée au propriétaire du fichier, puis publie ce commentaire :

```markdown
## ❌ Intégration du sprint 3 bloquée

Étape qui échoue : (compilation / tests / démo)
Message d'erreur : (copier ici)
Fichier en cause : (chemin) — propriétaire : @<login>
Issue de correction : #<numéro>
```

Le propriétaire corrige sur une nouvelle branche `fix/<numéro>-<sujet>` et ouvre une PR. Bamba refait la section 4, puis publie le commentaire ✅.
