# Sprint 4 — Design (LAG Inc.)

Date : 2026-11-24 · Démo : ce soir · Équipe : Almamy (BD), Aziz (backend), Babacar (interface), Bamba (intégration et tests)

## 1. Intention

Le cours évalue surtout la **gestion de projet**. Le code doit donc rester **le plus simple possible** : pas de hachage, pas de threads, pas d'architecture compliquée.

Ce soir, on montre une application Qt qui couvre tout le cycle : une personne s'inscrit, l'admin accepte son compte, un gestionnaire crée un projet et ses tâches, puis tout le monde fait avancer les tâches sur un **Kanban qui ressemble à celui de GitHub**.

## 2. Scénario de démo (critère de réussite)

1. Sur l'écran Connexion, « Créer un compte » : Karim Ndiaye s'inscrit. S'il tente de se connecter, il voit « Compte en attente de validation par l'administrateur. »
2. `admin@lag.com` ouvre Utilisateurs > Demandes en attente, choisit **Employé** pour Karim et clique sur **Accepter**.
3. `bdiasse@lag.com` (gestionnaire) crée le projet **PRJ-004**. Il ajoute la tâche « 1. Conception » et sa sous-tâche « 1.1 Maquettes », puis assigne 1.1 à Karim.
4. Vue **Kanban** : les 5 colonnes de GitHub. Le gestionnaire glisse des cartes d'une colonne à l'autre.
5. Karim se connecte, ouvre PRJ-004 et glisse **sa** carte jusqu'à « En revue ». La colonne « Terminée » lui est refusée, et les cartes des autres aussi.
6. Le gestionnaire glisse la carte dans « Terminée ». Vue **Liste** : l'arbre complet, que l'on peut déplier et replier.

## 3. Objectifs, non-objectifs, anti-objectifs

**Objectifs** : inscription et validation par l'admin (US-01 modifiée, US-04 modifiée), création de projet (US-08), tâches et sous-tâches (US-12, US-13), assignation d'un employé (US-16, issue #53), Kanban avec changement de statut (US-15, US-27).

**Non-objectifs (pas ce soir)** :
- modifier ou supprimer une tâche (US-14) ;
- changer le statut d'un projet (US-09) ;
- filtres et recherche (US-10) ;
- gabarits, feuilles de temps, tableau de bord ;
- somme des heures des sous-tâches (US-13, critère 3).

**Anti-objectifs** :
- casser la connexion du sprint 3 ;
- du SQL ailleurs que dans `src/dao/` ;
- un Kanban qui « marche » mais ne ressemble pas à GitHub.

## 4. Contraintes

- C++ / Qt 6 Widgets, MySQL 8 (`QMYSQL`), Windows 11, CMake, patron MVC.
- La Vue appelle le Contrôleur, le Contrôleur appelle le DAO. Requêtes préparées seulement.
- Mots de passe stockés tels quels (écart à ENF-03 déjà noté au sprint 3).
- On reprend les noms du plan commun du sprint 3 et du schéma d'Almamy (base `lag_gestion`).

## 5. Approches considérées

| Approche | Avantages | Inconvénients | Choix |
|---|---|---|---|
| **A. 5 listes Qt (`QListWidget`) avec glisser-déposer intégré, cartes stylées comme GitHub** | Peu de code (le glisser-déposer est fourni par Qt), faisable ce soir, look GitHub obtenu par le style | Carte = widget dans une liste : style à soigner | **Choisie** (« bien, simple et qui ressemble beaucoup à GitHub ») |
| B. Tableau dessiné à la main (`QGraphicsView`) | Liberté totale du rendu | 3 à 4 fois plus de code, risqué pour ce soir | Écartée |
| C. Pas de glisser-déposer, menu « Déplacer vers… » | Le plus sûr | Ne répond pas à la demande (glisser à la souris) | Écartée (gardée en secours dans le menu ⋯) |

## 6. Design

### 6.1 Données (Almamy)

- `utilisateur.id_role` devient **NULL possible**. Une **demande d'inscription** est un utilisateur avec `id_role = NULL` et `actif = 0`.
- Il n'y a **qu'un seul administrateur**, `admin@lag.com`, inséré par `donnees_demo.sql` comme dans le rapport du sprint 1.
- Nouvelles valeurs de `tache.statut` (on remplace les anciennes) :

| Valeur en BD | Colonne affichée | Couleur (comme GitHub) |
|---|---|---|
| `AFaire` | À faire | vert |
| `Prete` | Prête | bleu |
| `EnCours` | En cours | jaune |
| `EnRevue` | En revue | violet |
| `Terminee` | Terminée | orange |

  Une nouvelle tâche commence en `AFaire`.
- **Sous-tâches** : `tache.id_tache_parent`, profondeur illimitée.
- **Assignation** : un seul employé par tâche. On garde la table `affectation` et on remplace l'ancienne ligne à chaque nouvelle assignation.
- **Données de démo** : 3 à 5 tâches de PRJ-001 réparties dans les 5 statuts, et 1 demande d'inscription en attente.

### 6.2 Backend (Aziz)

| Classe | Ajouts |
|---|---|
| `UtilisateurDao` | `creerDemande`, `listerDemandes`, `accepter(id, role)`, `refuser(id)` (supprime la ligne), `listerEmployesActifs` |
| `AuthControleur` | `connecter` retourne aussi **`EnAttente`**, avec son message. `inscrire(nom, prenom, courriel, mdp)` : tous les champs sont requis et un courriel déjà utilisé est refusé. |
| `Projet`, `ProjetDao`, `ProjetControleur` | `lister()` selon le rôle : admin et gestionnaire voient tous les projets, l'employé voit ceux où il a une tâche. `creer(...)` : code unique, nom requis, fin après début, heures ≥ 0, le créateur devient responsable, statut `Actif`. |
| `Tache`, `TacheDao`, `TacheControleur` | `lister(idProjet)` (avec l'assigné), `creer(idProjet, idParent, titre, description, heures)`, `assigner(idTache, idEmploye)`, `changerStatut(idTache, statut)` |
| Règles (`TacheControleur::peutDeplacer`) | Le gestionnaire responsable du projet peut tout faire. L'employé ne déplace que **ses** tâches, et **jamais** vers `Terminee`. Les autres ne peuvent rien déplacer. Seul le gestionnaire responsable crée et assigne des tâches. |
| `Routeur` | L'employé a maintenant accès à Projets, Détail du projet et Kanban. |

### 6.3 Interface (Babacar)

- **Connexion** : un lien « Créer un compte » ouvre le dialogue Inscription (nom, prénom, courriel, mot de passe).
- **Utilisateurs (admin)** : un tableau « Demandes en attente » avec, pour chaque demande, nom, courriel, une liste de rôle (Gestionnaire ou Employé), Accepter et Refuser.
- **Projets** : un tableau (code, nom, gestionnaire, statut, heures) et un bouton **+ Nouveau projet** pour le gestionnaire. Un double-clic ouvre le détail.
- **Détail du projet** (mockups 3 et 4) :
  - en-tête du projet ;
  - les boutons **+ Ajouter une tâche**, **Liste** et **Kanban** ;
  - la vue **Liste** : un arbre (`QTreeWidget`) avec les colonnes N°, Tâche, Statut, Assigné à et H. est., que l'on peut déplier et replier ;
  - la vue **Kanban**, décrite ci-dessous.
- **Kanban, look GitHub** :
  - 5 colonnes sur fond gris clair ;
  - en-tête de colonne : un rond de couleur, le nom et le nombre de cartes ;
  - carte blanche aux coins arrondis, avec en petit gris `PRJ-004 · 1.1`, le titre, les initiales de l'assigné dans un rond, une pastille d'heures, et un bouton **⋯** en haut à droite ;
  - le bouton **⋯** propose : Ajouter une sous-tâche, Assigner un employé, Déplacer vers… (secours) ;
  - **glisser-déposer** entre les colonnes. Au dépôt, on appelle `changerStatut`. Si c'est refusé, on affiche un message et la carte revient à sa place, puis on recharge le tableau.

```
PRJ-004 — Refonte intranet             [+ Ajouter une tâche] [Liste] [Kanban]
● À faire 2   ● Prête 0   ● En cours 1     ● En revue 0   ● Terminée 0
┌─────────────┐           ┌─────────────┐
│PRJ-004 · 1 ⋯│           │PRJ-004 · 1.1⋯│
│Conception   │           │Maquettes    │
│     (5 h)   │           │(KN)   (3 h) │
└─────────────┘           └─────────────┘
```

- La numérotation 1, 1.1, 1.1.1 est calculée à l'affichage, selon l'ordre de création.

### 6.4 Intégration et tests (Bamba)

- Ajouter les nouveaux fichiers au `CMakeLists.txt`.
- Tests Qt (`tests/`) :
  1. une inscription crée un compte en attente, qui donne `EnAttente` à la connexion ;
  2. après acceptation, la connexion réussit ;
  3. un courriel déjà utilisé est refusé ;
  4. un projet avec une date de fin avant la date de début est refusé ;
  5. une sous-tâche est créée sous sa tâche parente ;
  6. un employé ne peut pas déplacer vers `Terminee` ;
  7. un employé ne peut pas déplacer la tâche d'un autre ;
  8. le gestionnaire peut tout déplacer.
- Faire tourner le scénario de démo (section 2) de bout en bout sur la vraie base MySQL avant la présentation.

### 6.5 Gestion de projet sur GitHub

Une fois le code fini, on le **divise entre les 4 membres** : une issue parente par membre, avec des sous-issues par fonctionnalité, en réutilisant #52, #53 et #54. Chacun a sa branche et sa Pull Request vers `develop`, relue par un autre membre. Je fournis les textes des issues et des PR, prêts à coller.

## 7. Laissé au constructeur

Couleurs exactes, marges, textes des messages, ordre des colonnes dans les tableaux, noms des fichiers `.ui` et des nouvelles classes, dans le respect des conventions du plan commun.

## 8. Choix faits par Claude (à vérifier)

1. Refuser une demande la **supprime** : la personne peut se réinscrire.
2. Les sous-tâches sont **aussi des cartes**, pour pouvoir les glisser, et l'arbre complet est dans la vue Liste.
3. Le gestionnaire voit **tous** les projets, mais ne modifie que les siens. L'employé voit seulement les projets où il a une tâche.
4. L'assignation ne propose que les employés actifs (US-16).
5. À l'inscription, le mot de passe est seulement obligatoire, sans règle de complexité ce soir.
6. Les 5 statuts remplacent les 4 du cahier : US-15 et les mockups 3 et 4 sont à mettre à jour dans le rapport du sprint.
