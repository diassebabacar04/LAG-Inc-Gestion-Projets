# Sprint 5 — Comment chacun pousse sa partie

## Pour la démo d'aujourd'hui (avant GitHub)

Utiliser **`LAG_sprint5_complet.zip`**, qui contient le projet entier et qui compile seul :

1. Installer la base (README, section 1).
2. Ouvrir `CMakeLists.txt` dans Qt Creator, compiler `lag_app`, puis créer `config.ini` (README, section 2).
3. Suivre le scénario de démo (README, section 5, « Sprint 5 »).

## Sur GitHub : une branche et une PR par membre

| Ordre | Membre | Zip | Branche (depuis `develop`) | Relu par |
|---|---|---|---|---|
| 1 | Almamy | `Almamy_BD_sprint5.zip` | `feature/sprint5-bd` | Aziz |
| 2 | Aziz | `Aziz_Backend_sprint5.zip` | `feature/sprint5-backend` | Bamba |
| 3 | Babacar | `Babacar_Interface_sprint5.zip` | `feature/sprint5-interface` | Aziz |
| 4 | Bamba | `Bamba_Integration_sprint5.zip` | `feature/sprint5-integration` | Almamy |

**Pourquoi Bamba en dernier :** son `CMakeLists.txt` liste tous les fichiers. Le projet compile donc seulement une fois les 4 parties dans `develop`.

## Étapes pour chaque membre

```
git checkout develop
git pull
git checkout -b feature/sprint5-<partie>
```

1. Extraire **son** zip à la racine du projet, en acceptant de remplacer les fichiers.
2. `git status` : vérifier que seuls **ses** dossiers ont changé (tableau « Qui possède quels fichiers » du README).
3. Commit et push :
   ```
   git add <ses dossiers>
   git commit -m "#<numéro de son issue parente> <résumé>"
   git push -u origin feature/sprint5-<partie>
   ```
4. Ouvrir la PR vers `develop` avec le texte de `sprint5-issues.md`, ajouter le relecteur et mettre la carte en **In review**.
5. Le relecteur lit le code, puis clique sur **Approve**. L'auteur fusionne.
6. Après la PR de Bamba : compiler `develop`, lancer `ctest` (8/8 attendu), et écrire le résultat dans un commentaire de la PR.

## Attention : la base change

Le sprint 5 ajoute la table `saisie_heures`. Avant la démo, **rejouer `bd/schema.sql`** puis `bd/donnees_demo.sql` (ou `bd/donnees_vierges.sql` pour une base vide avec seulement l'admin). La base `lag_gestion` est recréée : les données saisies à la main pendant les tests sont perdues.

Ce code part du sprint 4 tel qu'il a été livré. Si un membre a changé ses fichiers depuis, il compare les deux versions avant de remplacer.
