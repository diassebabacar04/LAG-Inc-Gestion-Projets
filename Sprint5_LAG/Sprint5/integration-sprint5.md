# Sprint 5 — Intégration par Bamba et confirmation à l'équipe

Issues du sprint : Sprint 5 – Base de données, Sprint 5 – Backend, Sprint 5 – Interface, Sprint 5 – Intégration et tests.  
User stories visées : US-03, US-05, US-06, US-09, US-11, US-14, US-16 à US-29.

## 1. Ce que chaque membre pousse

Chacun crée sa branche **depuis `develop`**, extrait **son** zip à la racine du projet, vérifie avec `git status` que seuls **ses** dossiers ont changé, puis fait commit, push et une Pull Request vers `develop`.

| Ordre | Membre | Zip | Dossiers (et rien d'autre) | Branche | Issue | Relu par |
|---|---|---|---|---|---|---|
| 1 | Almamy | `Almamy_BD_sprint5.zip` | `bd/` | `feature/sprint5-bd` | Sprint 5 – Base de données | Aziz |
| 2 | Aziz | `Aziz_Backend_sprint5.zip` | `src/modele/`, `src/dao/`, `src/controleur/`, `docs/superpowers/` | `feature/sprint5-backend` | Sprint 5 – Backend | Bamba |
| 3 | Babacar | `Babacar_Interface_sprint5.zip` | `src/vue/` | `feature/sprint5-interface` | Sprint 5 – Interface | Aziz |
| 4 | Bamba | `Bamba_Integration_sprint5.zip` | `CMakeLists.txt`, `config.exemple.ini`, `.gitignore`, `README.md`, `src/main.cpp`, `src/commun/`, `tests/`, `docs/gestion/` | `feature/sprint5-integration` | Sprint 5 – Intégration et tests | Almamy |

```
git checkout develop
git pull
git checkout -b <branche du tableau>
(extraire son zip à la racine, accepter de remplacer)
git status
git add <ses dossiers>
git commit -m "<issue> Sprint 5 : <résumé>"
git push -u origin <branche>
```

Dans la PR : titre clair, `Closes <issues>` dans la description, le relecteur du tableau dans **Reviewers**, soi-même dans **Assignees**, et la carte passe en **In review**. Le relecteur compile, teste, commente, puis clique **Approve**.

> La base change au sprint 5 (table `saisie_heures`) : tout le monde rejoue `schema.sql` avant de tester.

## 2. Ordre des fusions (Bamba donne le tour)

Toujours dans cet ordre : **BD → Backend → Interface → Intégration (Bamba en dernier)**. Après l'**Approve** du relecteur, l'auteur clique **Merge**, seulement quand c'est son tour. Bamba annonce le tour par un commentaire dans la PR : « À toi de fusionner ».

Pourquoi Bamba en dernier : son `CMakeLists.txt` liste les fichiers de tout le monde. Le projet complet compile donc seulement quand les 4 parties sont dans `develop`.

## 3. Ce que Bamba vérifie après chaque fusion

Après chaque PR fusionnée : `git checkout develop` puis `git pull`.

| Après la PR de | Vérification |
|---|---|
| Almamy (BD) | Workbench : `schema.sql` puis `donnees_demo.sql` ; `SELECT COUNT(*) FROM saisie_heures;` donne 21. La nouvelle table `saisie_heures` existe. |
| Aziz (backend) | Seuls `src/modele/`, `src/dao/`, `src/controleur/` ont changé (Files changed). |
| Babacar (interface) | Seul `src/vue/` a changé ; captures des nouveaux écrans dans la PR. |
| Bamba (intégration) | Compilation complète, tests et scénario de démo : section 4. |

Si une PR touche le dossier d'un autre membre : Bamba ne fusionne pas et écrit un commentaire « Request changes ».

## 4. Vérification complète (après la 4ᵉ fusion)

1. `git checkout develop`, `git pull`, puis **supprimer le dossier `build/`** (compilation propre).
2. MySQL Workbench : `bd/schema.sql` puis `bd/donnees_demo.sql` (**Run Script**), sans erreur.
3. Qt Creator : ouvrir `CMakeLists.txt`, kit MinGW 64 bits, **Configurer**, **Ctrl+B** : 0 erreur.
4. Copier `config.ini` (avec le mot de passe MySQL) à côté de `lag_app.exe`.
5. Tests : `ctest --test-dir build` (avec `LAG_TEST_UTILISATEUR` et `LAG_TEST_MDP`) → **8/8 (les 7 du sprint 4 + `test_sprint5`, 21 cas)**.
6. Scénario de démo (README, section 5), cible **lag_app**, bouton ▶ :
   - `asylla@lag.com` : Mes tâches (totaux), Feuille de temps : saisir 3 h, effacer avec confirmation, Soumettre
   - `fdiop@lag.com` : feuille rejetée avec le commentaire en rouge
   - `bdiasse@lag.com` : Approbations (Voir, Approuver, Refuser avec commentaire), Tableau de bord, Exporter en CSV
   - PRJ-001 : changer le statut, Modifier/Supprimer une tâche, Enregistrer comme gabarit ; Modèles : créer un projet depuis un gabarit
   - `admin@lag.com` : Modifier et Désactiver un compte ; Mon mot de passe
7. Prendre 2 ou 3 captures (écran d'accueil, résultat de `ctest`).

## 5. Comment Bamba confirme à l'équipe (trace GitHub)

**a) Commentaire de confirmation** dans l'issue **Sprint 5 – Intégration et tests** (copier, remplir, publier) :

```markdown
## ✅ Intégration du sprint 5 terminée

`develop` au commit `<7 premiers caractères du dernier commit>` après les 4 PR : #<BD> #<Backend> #<Interface> #<Intégration>

| Vérification | Résultat |
|---|---|
| Scripts SQL (schema + démo) | OK |
| Compilation Qt Creator (Windows 11, MinGW) | OK, 0 erreur |
| Tests `ctest` | 8/8 OK |
| Scénario de démo (README §5) | OK |

User stories vérifiées : US-03, US-05, US-06, US-09, US-11, US-14, US-16 à US-29
Captures : (glisser les images ici)

@Almamy1999 @Ahziz20033 @diassebabacar04 : intégration OK, faites `git pull` sur `develop`.
```

**b) Les cartes du Kanban** : sur chaque user story vérifiée, cocher les critères d'acceptation, commenter « Vérifié par Bamba le JJ/MM » et mettre la carte dans **Done**. Une user story pas complètement vérifiée reste ouverte pour le sprint suivant.

**c) Fin de sprint** : Bamba ouvre la PR `develop` → `main` intitulée **« Fin du sprint 5 »**. Aziz (Scrum Master) la fusionne après la revue de sprint, puis crée la release **`sprint-5`** (onglet Releases > Draft a new release > tag `sprint-5` sur `main`).

**d) S'il y a un problème** : Bamba n'écrit pas « OK ». Il crée une issue `bug` assignée au propriétaire du fichier, puis publie ce commentaire :

```markdown
## ❌ Intégration du sprint 5 bloquée

Étape qui échoue : (compilation / tests / démo)
Message d'erreur : (copier ici)
Fichier en cause : (chemin) — propriétaire : @<login>
Issue de correction : #<numéro>
```

Le propriétaire corrige sur une nouvelle branche `fix/<numéro>-<sujet>` et ouvre une PR. Bamba refait la section 4, puis publie le commentaire ✅.
