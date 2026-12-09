# Sprint 4 — Comment chacun pousse sa partie

## Pour la démo de ce soir (avant GitHub)

Utiliser **`LAG_sprint4_complet.zip`**, qui contient le projet entier et qui compile seul :

1. Installer la base (README, section 1).
2. Ouvrir `CMakeLists.txt` dans Qt Creator, compiler `lag_app`, puis créer `config.ini` (README, section 2).
3. Suivre le scénario de démo (README, section 5).

## Sur GitHub : une branche et une PR par membre

| Ordre | Membre | Zip | Branche (depuis `develop`) | Relu par |
|---|---|---|---|---|
| 1 | Almamy | `Almamy_BD.zip` | `feature/sprint4-bd` | Aziz |
| 2 | Aziz | `Aziz_Backend.zip` | `feature/sprint4-backend` | Bamba |
| 3 | Babacar | `Babacar_Interface.zip` | `feature/sprint4-interface` | Aziz |
| 4 | Bamba | `Bamba_Integration.zip` | `feature/sprint4-integration` | Almamy |

**Pourquoi Bamba en dernier :** son `CMakeLists.txt` liste tous les fichiers. Le projet compile donc seulement une fois les 4 parties dans `develop`.

## Étapes pour chaque membre

```
git checkout develop
git pull
git checkout -b feature/sprint4-<partie>
```

1. Extraire **son** zip à la racine du projet, en acceptant de remplacer les fichiers.
2. `git status` : vérifier que seuls **ses** dossiers ont changé (tableau « Qui possède quels fichiers » du README).
3. Commit et push :
   ```
   git add <ses dossiers>
   git commit -m "#<numéro de son issue parente> <résumé>"
   git push -u origin feature/sprint4-<partie>
   ```
4. Ouvrir la PR vers `develop` avec le texte de `sprint4-issues.md`, ajouter le relecteur et mettre la carte en **In review**.
5. Le relecteur lit le code, puis clique sur **Approve**. L'auteur fusionne.
6. Après la PR de Bamba : compiler `develop`, lancer `ctest`, et écrire le résultat dans un commentaire de la PR.

## Attention : fichiers déjà présents dans le dépôt

Ce code a été écrit sans accès au dépôt. Il suit les noms du plan commun du sprint 3. Si un fichier existe déjà (par exemple `BaseDeDonnees.cpp`, `CMakeLists.txt` ou des écrans `.ui` du sprint 3), son propriétaire compare les deux versions avant de remplacer, et garde ce qui marche déjà.
