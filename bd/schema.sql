-- =====================================================================
-- LAG Inc. — Application de gestion de projets
-- bd/schema.sql — Schéma complet de la base lag_gestion (MySQL 8)
--
-- Responsable : Almamy Sylla — Issue #46 (Sprint 3)
-- Relu par    : Aziz
--
-- Tables et colonnes reprises du diagramme de base de données du
-- sprint 1, sans la table membre_projet (retirée : l'appartenance d'un
-- employé à un projet se déduit de ses affectations).
--
-- Ce script recrée la base depuis zéro. Il peut être lancé plusieurs
-- fois de suite sans erreur (il supprime d'abord la base existante).
--
-- Conventions (plan commun du sprint 3) :
--   - noms SQL en snake_case, sans accents ;
--   - clés primaires AUTO_INCREMENT, moteur InnoDB, utf8mb4 ;
--   - statuts stockés exactement comme dans « Contrats communs ».
-- =====================================================================

SET NAMES utf8mb4;
DROP DATABASE IF EXISTS lag_gestion;
CREATE DATABASE lag_gestion CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE lag_gestion;

-- ---------------------------------------------------------------------
-- 1. role : les 3 rôles de l'application
-- ---------------------------------------------------------------------
CREATE TABLE role (
    id_role   INT          NOT NULL AUTO_INCREMENT,
    nom_role  VARCHAR(50)  NOT NULL,
    CONSTRAINT pk_role PRIMARY KEY (id_role),
    CONSTRAINT uq_role_nom UNIQUE (nom_role),
    CONSTRAINT ck_role_nom CHECK (nom_role IN ('Administrateur', 'Gestionnaire', 'Employe'))
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 2. utilisateur : comptes de connexion (US-01, US-03)
--    mot_de_passe_hash contient un hash bcrypt, jamais le mot de passe.
-- ---------------------------------------------------------------------
CREATE TABLE utilisateur (
    id_utilisateur     INT           NOT NULL AUTO_INCREMENT,
    id_role            INT           NOT NULL,
    nom                VARCHAR(100)  NOT NULL,
    prenom             VARCHAR(100)  NOT NULL,
    courriel           VARCHAR(255)  NOT NULL,
    mot_de_passe_hash  VARCHAR(255)  NOT NULL,
    actif              BOOLEAN       NOT NULL DEFAULT TRUE,
    CONSTRAINT pk_utilisateur PRIMARY KEY (id_utilisateur),
    CONSTRAINT uq_utilisateur_courriel UNIQUE (courriel),
    CONSTRAINT fk_utilisateur_role FOREIGN KEY (id_role)
        REFERENCES role (id_role) ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 3. modele_projet : gabarits de projet réutilisables
--    (créée avant projet, qui peut y faire référence)
-- ---------------------------------------------------------------------
CREATE TABLE modele_projet (
    id_modele    INT           NOT NULL AUTO_INCREMENT,
    nom          VARCHAR(150)  NOT NULL,
    description  TEXT          NULL,
    CONSTRAINT pk_modele_projet PRIMARY KEY (id_modele),
    CONSTRAINT uq_modele_projet_nom UNIQUE (nom)
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 4. modele_tache : tâches d'un gabarit, hiérarchiques
-- ---------------------------------------------------------------------
CREATE TABLE modele_tache (
    id_modele_tache         INT           NOT NULL AUTO_INCREMENT,
    id_modele               INT           NOT NULL,
    id_parent_modele_tache  INT           NULL,
    titre                   VARCHAR(150)  NOT NULL,
    heures_estimees         DECIMAL(6,2)  NULL,
    CONSTRAINT pk_modele_tache PRIMARY KEY (id_modele_tache),
    CONSTRAINT ck_modele_tache_heures CHECK (heures_estimees IS NULL OR heures_estimees >= 0),
    CONSTRAINT fk_modele_tache_modele FOREIGN KEY (id_modele)
        REFERENCES modele_projet (id_modele) ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_modele_tache_parent FOREIGN KEY (id_parent_modele_tache)
        REFERENCES modele_tache (id_modele_tache) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 5. projet : projets gérés par un gestionnaire, créés ou non
--    à partir d'un gabarit (id_modele optionnel)
-- ---------------------------------------------------------------------
CREATE TABLE projet (
    id_projet        INT           NOT NULL AUTO_INCREMENT,
    id_gestionnaire  INT           NOT NULL,
    id_modele        INT           NULL,
    code             VARCHAR(30)   NOT NULL,
    nom              VARCHAR(150)  NOT NULL,
    description      TEXT          NULL,
    heures_prevues   DECIMAL(8,2)  NULL,
    date_debut       DATE          NOT NULL,
    date_fin         DATE          NULL,
    statut           VARCHAR(30)   NOT NULL DEFAULT 'Actif',
    CONSTRAINT pk_projet PRIMARY KEY (id_projet),
    CONSTRAINT uq_projet_code UNIQUE (code),
    CONSTRAINT ck_projet_statut CHECK (statut IN ('Actif', 'EnAttente', 'Complete')),
    CONSTRAINT ck_projet_dates CHECK (date_fin IS NULL OR date_fin >= date_debut),
    CONSTRAINT ck_projet_heures CHECK (heures_prevues IS NULL OR heures_prevues >= 0),
    CONSTRAINT fk_projet_gestionnaire FOREIGN KEY (id_gestionnaire)
        REFERENCES utilisateur (id_utilisateur) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_projet_modele FOREIGN KEY (id_modele)
        REFERENCES modele_projet (id_modele) ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 6. tache : tâches d'un projet, hiérarchiques
--    id_tache_parent est NULL pour une tâche de premier niveau.
-- ---------------------------------------------------------------------
CREATE TABLE tache (
    id_tache         INT           NOT NULL AUTO_INCREMENT,
    id_projet        INT           NOT NULL,
    id_tache_parent  INT           NULL,
    titre            VARCHAR(150)  NOT NULL,
    description      TEXT          NULL,
    heures_estimees  DECIMAL(6,2)  NULL,
    statut           VARCHAR(30)   NOT NULL DEFAULT 'Active',
    CONSTRAINT pk_tache PRIMARY KEY (id_tache),
    CONSTRAINT ck_tache_statut CHECK (statut IN ('Active', 'EnAttente', 'EnRevision', 'Fermee')),
    CONSTRAINT ck_tache_heures CHECK (heures_estimees IS NULL OR heures_estimees >= 0),
    CONSTRAINT fk_tache_projet FOREIGN KEY (id_projet)
        REFERENCES projet (id_projet) ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_tache_parent FOREIGN KEY (id_tache_parent)
        REFERENCES tache (id_tache) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 7. affectation : quel employé travaille sur quelle tâche
--    (remplace aussi membre_projet : les projets d'un employé sont
--     ceux des tâches qui lui sont affectées)
-- ---------------------------------------------------------------------
CREATE TABLE affectation (
    id_affectation    INT   NOT NULL AUTO_INCREMENT,
    id_tache          INT   NOT NULL,
    id_utilisateur    INT   NOT NULL,
    date_affectation  DATE  NOT NULL DEFAULT (CURRENT_DATE),
    CONSTRAINT pk_affectation PRIMARY KEY (id_affectation),
    CONSTRAINT uq_affectation UNIQUE (id_tache, id_utilisateur),
    CONSTRAINT fk_affectation_tache FOREIGN KEY (id_tache)
        REFERENCES tache (id_tache) ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_affectation_utilisateur FOREIGN KEY (id_utilisateur)
        REFERENCES utilisateur (id_utilisateur) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 8. feuille_temps : une feuille par employé et par semaine
--    id_gestionnaire_validation = le gestionnaire qui approuve ou rejette.
-- ---------------------------------------------------------------------
CREATE TABLE feuille_temps (
    id_feuille                  INT          NOT NULL AUTO_INCREMENT,
    id_utilisateur              INT          NOT NULL,
    id_gestionnaire_validation  INT          NULL,
    debut_semaine               DATE         NOT NULL,
    fin_semaine                 DATE         NOT NULL,
    statut                      VARCHAR(25)  NOT NULL DEFAULT 'Brouillon',
    commentaire_rejet           TEXT         NULL,
    date_decision               DATETIME     NULL,
    CONSTRAINT pk_feuille_temps PRIMARY KEY (id_feuille),
    CONSTRAINT uq_feuille_temps_semaine UNIQUE (id_utilisateur, debut_semaine),
    CONSTRAINT ck_feuille_temps_statut CHECK (statut IN ('Brouillon', 'Soumise', 'Approuvee', 'Rejetee')),
    CONSTRAINT ck_feuille_temps_dates CHECK (fin_semaine >= debut_semaine),
    CONSTRAINT fk_feuille_temps_utilisateur FOREIGN KEY (id_utilisateur)
        REFERENCES utilisateur (id_utilisateur) ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_feuille_temps_validateur FOREIGN KEY (id_gestionnaire_validation)
        REFERENCES utilisateur (id_utilisateur) ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE = InnoDB;

-- ---------------------------------------------------------------------
-- 9. saisie_heures : heures d'une feuille, par affectation et par jour
-- ---------------------------------------------------------------------
CREATE TABLE saisie_heures (
    id_saisie       INT           NOT NULL AUTO_INCREMENT,
    id_affectation  INT           NOT NULL,
    id_feuille      INT           NOT NULL,
    date_travail    DATE          NOT NULL,
    nb_heures       DECIMAL(4,2)  NOT NULL,
    description     TEXT          NULL,
    CONSTRAINT pk_saisie_heures PRIMARY KEY (id_saisie),
    CONSTRAINT uq_saisie_heures UNIQUE (id_feuille, id_affectation, date_travail),
    CONSTRAINT ck_saisie_heures_nb CHECK (nb_heures >= 0 AND nb_heures <= 24),
    CONSTRAINT fk_saisie_heures_affectation FOREIGN KEY (id_affectation)
        REFERENCES affectation (id_affectation) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_saisie_heures_feuille FOREIGN KEY (id_feuille)
        REFERENCES feuille_temps (id_feuille) ON UPDATE CASCADE ON DELETE CASCADE
) ENGINE = InnoDB;

-- Index utiles pour les écrans (Kanban, Mes tâches, Approbations)
CREATE INDEX ix_tache_projet_statut   ON tache (id_projet, statut);
CREATE INDEX ix_feuille_temps_statut  ON feuille_temps (statut);
