# Dictionnaire de données — base `lag_gestion`

Sprint 3 · Issue #46 · Almamy Sylla · généré depuis la base créée par `bd/schema.sql` (MySQL 8). Diagramme : `bd/diagramme_bd.drawio`.

Légende : **PK** clé primaire · **FK** clé étrangère · **UQ** unique · **NN** NOT NULL.

## Vue d'ensemble

| Groupe | Table | Rôle |
|---|---|---|
| Comptes | `role` | Les 3 rôles de l'application (Administrateur, Gestionnaire, Employe). |
| Comptes | `utilisateur` | Comptes de connexion. Le mot de passe est stocké en hash bcrypt. Un compte inactif ne peut pas se connecter (US-01). |
| Projets et tâches | `projet` | Projets de l'entreprise. Chaque projet a un gestionnaire responsable, un code unique (PRJ-001...) et peut venir d'un gabarit. |
| Projets et tâches | `tache` | Tâches d'un projet. Une tâche peut avoir une tâche parente (hiérarchie sur plusieurs niveaux). |
| Projets et tâches | `affectation` | Association plusieurs-à-plusieurs : quels employés travaillent sur quelle tâche. Les projets d'un employé se déduisent de ses affectations. |
| Temps | `feuille_temps` | Une feuille de temps par employé et par semaine, avec son cycle d'approbation. |
| Temps | `saisie_heures` | Les heures d'une feuille de temps, par affectation (employé + tâche) et par jour (0 à 24 h). |
| Gabarits | `modele_projet` | Gabarits de projet réutilisables. |
| Gabarits | `modele_tache` | Tâches d'un gabarit, hiérarchiques comme les tâches d'un projet. |

## Relations

| Table | Colonne | Référence | Cardinalité | Si le parent est supprimé |
|---|---|---|---|---|
| `affectation` | `id_tache` | `tache.id_tache` | plusieurs `affectation` → 1 `tache` | supprimé aussi (CASCADE) |
| `affectation` | `id_utilisateur` | `utilisateur.id_utilisateur` | plusieurs `affectation` → 1 `utilisateur` | supprimé aussi (CASCADE) |
| `feuille_temps` | `id_utilisateur` | `utilisateur.id_utilisateur` | plusieurs `feuille_temps` → 1 `utilisateur` | supprimé aussi (CASCADE) |
| `feuille_temps` | `id_gestionnaire_validation` | `utilisateur.id_utilisateur` | plusieurs `feuille_temps` → 0..1 `utilisateur` | mis à NULL (SET NULL) |
| `modele_tache` | `id_modele` | `modele_projet.id_modele` | plusieurs `modele_tache` → 1 `modele_projet` | supprimé aussi (CASCADE) |
| `modele_tache` | `id_parent_modele_tache` | `modele_tache.id_modele_tache` | plusieurs `modele_tache` → 0..1 `modele_tache` | supprimé aussi (CASCADE) |
| `projet` | `id_gestionnaire` | `utilisateur.id_utilisateur` | plusieurs `projet` → 1 `utilisateur` | suppression refusée (RESTRICT) |
| `projet` | `id_modele` | `modele_projet.id_modele` | plusieurs `projet` → 0..1 `modele_projet` | mis à NULL (SET NULL) |
| `saisie_heures` | `id_affectation` | `affectation.id_affectation` | plusieurs `saisie_heures` → 1 `affectation` | suppression refusée (RESTRICT) |
| `saisie_heures` | `id_feuille` | `feuille_temps.id_feuille` | plusieurs `saisie_heures` → 1 `feuille_temps` | supprimé aussi (CASCADE) |
| `tache` | `id_tache_parent` | `tache.id_tache` | plusieurs `tache` → 0..1 `tache` | supprimé aussi (CASCADE) |
| `tache` | `id_projet` | `projet.id_projet` | plusieurs `tache` → 1 `projet` | supprimé aussi (CASCADE) |
| `utilisateur` | `id_role` | `role.id_role` | plusieurs `utilisateur` → 1 `role` | suppression refusée (RESTRICT) |

## `role`

Les 3 rôles de l'application (Administrateur, Gestionnaire, Employe).

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_role` | int | PK | oui |  | AUTO_INCREMENT |
| `nom_role` | varchar(50) | UQ | oui |  |  |

Contraintes :

- `uq_role_nom` : UNIQUE (nom_role)
- `ck_role_nom` : CHECK `(nom_role in ('Administrateur','Gestionnaire','Employe'))`

## `utilisateur`

Comptes de connexion. Le mot de passe est stocké en hash bcrypt. Un compte inactif ne peut pas se connecter (US-01).

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_utilisateur` | int | PK | oui |  | AUTO_INCREMENT |
| `id_role` | int | FK | oui |  | → `role.id_role` |
| `nom` | varchar(100) |  | oui |  |  |
| `prenom` | varchar(100) |  | oui |  |  |
| `courriel` | varchar(255) | UQ | oui |  |  |
| `mot_de_passe_hash` | varchar(255) |  | oui |  |  |
| `actif` | tinyint(1) |  | oui | `1` |  |

Contraintes :

- `uq_utilisateur_courriel` : UNIQUE (courriel)

## `projet`

Projets de l'entreprise. Chaque projet a un gestionnaire responsable, un code unique (PRJ-001...) et peut venir d'un gabarit.

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_projet` | int | PK | oui |  | AUTO_INCREMENT |
| `id_gestionnaire` | int | FK | oui |  | → `utilisateur.id_utilisateur` |
| `id_modele` | int | FK |  |  | → `modele_projet.id_modele` |
| `code` | varchar(30) | UQ | oui |  |  |
| `nom` | varchar(150) |  | oui |  |  |
| `description` | text |  |  |  |  |
| `heures_prevues` | decimal(8,2) |  |  |  |  |
| `date_debut` | date |  | oui |  |  |
| `date_fin` | date |  |  |  |  |
| `statut` | varchar(30) |  | oui | `Actif` |  |

Contraintes :

- `uq_projet_code` : UNIQUE (code)
- `ck_projet_statut` : CHECK `(statut in ('Actif','EnAttente','Complete'))`
- `ck_projet_dates` : CHECK `((date_fin is null) or (date_fin >= date_debut))`
- `ck_projet_heures` : CHECK `((heures_prevues is null) or (heures_prevues >= 0))`

## `tache`

Tâches d'un projet. Une tâche peut avoir une tâche parente (hiérarchie sur plusieurs niveaux).

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_tache` | int | PK | oui |  | AUTO_INCREMENT |
| `id_projet` | int | FK | oui |  | → `projet.id_projet` |
| `id_tache_parent` | int | FK |  |  | → `tache.id_tache` |
| `titre` | varchar(150) |  | oui |  |  |
| `description` | text |  |  |  |  |
| `heures_estimees` | decimal(6,2) |  |  |  |  |
| `statut` | varchar(30) |  | oui | `Active` |  |

Contraintes :

- `ck_tache_heures` : CHECK `((heures_estimees is null) or (heures_estimees >= 0))`
- `ck_tache_statut` : CHECK `(statut in ('Active','EnAttente','EnRevision','Fermee'))`

## `affectation`

Association plusieurs-à-plusieurs : quels employés travaillent sur quelle tâche. Les projets d'un employé se déduisent de ses affectations.

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_affectation` | int | PK | oui |  | AUTO_INCREMENT |
| `id_tache` | int | FK | oui |  | → `tache.id_tache` |
| `id_utilisateur` | int | FK | oui |  | → `utilisateur.id_utilisateur` |
| `date_affectation` | date |  | oui | `curdate()` |  |

Contraintes :

- `uq_affectation` : UNIQUE (id_tache, id_utilisateur)

## `feuille_temps`

Une feuille de temps par employé et par semaine, avec son cycle d'approbation.

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_feuille` | int | PK | oui |  | AUTO_INCREMENT |
| `id_utilisateur` | int | FK | oui |  | → `utilisateur.id_utilisateur` |
| `id_gestionnaire_validation` | int | FK |  |  | → `utilisateur.id_utilisateur` |
| `debut_semaine` | date |  | oui |  |  |
| `fin_semaine` | date |  | oui |  |  |
| `statut` | varchar(25) |  | oui | `Brouillon` |  |
| `commentaire_rejet` | text |  |  |  |  |
| `date_decision` | datetime |  |  |  |  |

Contraintes :

- `uq_feuille_temps_semaine` : UNIQUE (id_utilisateur, debut_semaine)
- `ck_feuille_temps_dates` : CHECK `(fin_semaine >= debut_semaine)`
- `ck_feuille_temps_statut` : CHECK `(statut in ('Brouillon','Soumise','Approuvee','Rejetee'))`

## `saisie_heures`

Les heures d'une feuille de temps, par affectation (employé + tâche) et par jour (0 à 24 h).

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_saisie` | int | PK | oui |  | AUTO_INCREMENT |
| `id_affectation` | int | FK | oui |  | → `affectation.id_affectation` |
| `id_feuille` | int | FK | oui |  | → `feuille_temps.id_feuille` |
| `date_travail` | date |  | oui |  |  |
| `nb_heures` | decimal(4,2) |  | oui |  |  |
| `description` | text |  |  |  |  |

Contraintes :

- `uq_saisie_heures` : UNIQUE (id_feuille, id_affectation, date_travail)
- `ck_saisie_heures_nb` : CHECK `((nb_heures >= 0) and (nb_heures <= 24))`

## `modele_projet`

Gabarits de projet réutilisables.

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_modele` | int | PK | oui |  | AUTO_INCREMENT |
| `nom` | varchar(150) | UQ | oui |  |  |
| `description` | text |  |  |  |  |

Contraintes :

- `uq_modele_projet_nom` : UNIQUE (nom)

## `modele_tache`

Tâches d'un gabarit, hiérarchiques comme les tâches d'un projet.

| Colonne | Type | Clé | NN | Défaut | Remarque |
|---|---|---|---|---|---|
| `id_modele_tache` | int | PK | oui |  | AUTO_INCREMENT |
| `id_modele` | int | FK | oui |  | → `modele_projet.id_modele` |
| `id_parent_modele_tache` | int | FK |  |  | → `modele_tache.id_modele_tache` |
| `titre` | varchar(150) |  | oui |  |  |
| `heures_estimees` | decimal(6,2) |  |  |  |  |

Contraintes :

- `ck_modele_tache_heures` : CHECK `((heures_estimees is null) or (heures_estimees >= 0))`

## Valeurs fixes (plan commun, « Contrats communs »)

| Colonne | Valeurs stockées | Texte affiché |
|---|---|---|
| `role.nom_role` | `Administrateur`, `Gestionnaire`, `Employe` | Administrateur, Gestionnaire, Employé |
| `projet.statut` | `Actif`, `EnAttente`, `Complete` | Actif, En attente, Complété |
| `tache.statut` | `Active`, `EnAttente`, `EnRevision`, `Fermee` | Active, En attente, En révision, Terminée/Fermée |
| `feuille_temps.statut` | `Brouillon`, `Soumise`, `Approuvee`, `Rejetee` | Brouillon, Soumise, Approuvée, Rejetée |

## Choix de modélisation

- **Noms** : tables et colonnes reprises du diagramme de base de données du sprint 1.
- **Pas de table `membre_projet`** : retirée du diagramme du sprint 1. Un employé fait partie d'un projet dès qu'il a une affectation sur une de ses tâches (`affectation` → `tache` → `projet`). Les heures passent elles aussi par `affectation`. Changement à annoncer dans #46 (règle 1 du plan).
- **Hiérarchie des tâches** : `tache.id_tache_parent` pointe vers `tache` (NULL au premier niveau). Même principe pour `modele_tache.id_parent_modele_tache`. Le nombre de niveaux est illimité (la démo en a 3).
- **Gabarits** : tables `modele_projet` / `modele_tache` (décision du sprint 3 : on retire l'attribut `estGabarit` du diagramme de classes). `projet.id_modele` garde le gabarit d'origine ; il passe à NULL si le gabarit est supprimé.
- **Statuts** : stockés en texte sans accent, limités par un CHECK. Le Contrôleur traduit en texte affiché avec accents.
- **Feuille de temps** : une seule feuille par employé et par semaine (`UNIQUE (id_utilisateur, debut_semaine)`), `fin_semaine` ≥ `debut_semaine`. `id_gestionnaire_validation` = le gestionnaire qui approuve ou rejette (NULL tant qu'aucun n'est désigné).
- **Heures** : `saisie_heures.nb_heures` entre 0 et 24, une seule ligne par feuille, affectation et jour. Passer par `affectation` garantit qu'un employé ne saisit des heures que sur une tâche qui lui est affectée.
- **Suppression** : supprimer un projet supprime ses tâches et affectations, sauf si des heures y sont saisies (RESTRICT sur `saisie_heures.id_affectation`). On ne peut pas supprimer un utilisateur qui gère un projet.
- **Mot de passe** : seulement le hash bcrypt (`mot_de_passe_hash`, 60 caractères, colonne de 255 pour l'avenir).

## Lien avec le code (pour Aziz et Bamba)

`UtilisateurDao::trouverParCourriel` (requête préparée) :

```sql
SELECT u.id_utilisateur, u.nom, u.prenom, u.courriel, u.mot_de_passe_hash, r.nom_role, u.actif
FROM utilisateur u
JOIN role r ON r.id_role = u.id_role
WHERE u.courriel = :courriel;
```

Ces colonnes correspondent une à une à la structure `Utilisateur` (`id`, `nom`, `prenom`, `courriel`, `motDePasseHash`, `role`, `actif`).

## Questions ouvertes au PO qui touchent la base

- « Terminée » et « Fermée » : un statut ou deux ? Aujourd'hui un seul (`Fermee`). En ajouter un = modifier `ck_tache_statut`.
- Approbation par projet ? Aujourd'hui la feuille entière est approuvée par un gestionnaire. Par projet, il faudrait une table d'approbation par (feuille, projet).
- Heures sur une tâche parente ? Aujourd'hui la base le permet ; la règle sera vérifiée dans le Contrôleur si le PO l'interdit.
- Le gestionnaire saisit-il ses heures ? La base le permet déjà (aucune restriction de rôle sur `feuille_temps`).
