-- =====================================================================
-- LAG Inc. — Schéma de la base (sprint 3, #46)      Responsable : Almamy
-- MySQL 8. Rejouable : supprime et recrée la base.
-- Les 10 tables du diagramme de base de données du sprint 1.
-- Statuts : voir « Valeurs fixes » du plan commun du sprint 3.
-- =====================================================================

DROP DATABASE IF EXISTS lag_gestion;
CREATE DATABASE lag_gestion CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE lag_gestion;

CREATE TABLE role (
    id_role   INT AUTO_INCREMENT PRIMARY KEY,
    nom_role  VARCHAR(50) NOT NULL UNIQUE
) ENGINE=InnoDB;

CREATE TABLE utilisateur (
    id_utilisateur     INT AUTO_INCREMENT PRIMARY KEY,
    id_role            INT NOT NULL,
    nom                VARCHAR(100) NOT NULL,
    prenom             VARCHAR(100) NOT NULL,
    courriel           VARCHAR(255) NOT NULL UNIQUE,
    mot_de_passe_hash  VARCHAR(255) NOT NULL,
    actif              BOOLEAN NOT NULL DEFAULT TRUE,
    CONSTRAINT fk_utilisateur_role FOREIGN KEY (id_role) REFERENCES role (id_role)
) ENGINE=InnoDB;

CREATE TABLE modele_projet (
    id_modele    INT AUTO_INCREMENT PRIMARY KEY,
    nom          VARCHAR(150) NOT NULL,
    description  TEXT
) ENGINE=InnoDB;

CREATE TABLE modele_tache (
    id_modele_tache         INT AUTO_INCREMENT PRIMARY KEY,
    id_modele               INT NOT NULL,
    id_parent_modele_tache  INT NULL,
    titre                   VARCHAR(150) NOT NULL,
    heures_estimees         DECIMAL(7,2) NOT NULL DEFAULT 0,
    CONSTRAINT ck_modele_tache_heures CHECK (heures_estimees >= 0),
    CONSTRAINT fk_modele_tache_modele FOREIGN KEY (id_modele) REFERENCES modele_projet (id_modele) ON DELETE CASCADE,
    CONSTRAINT fk_modele_tache_parent FOREIGN KEY (id_parent_modele_tache) REFERENCES modele_tache (id_modele_tache) ON DELETE CASCADE
) ENGINE=InnoDB;

CREATE TABLE projet (
    id_projet        INT AUTO_INCREMENT PRIMARY KEY,
    id_gestionnaire  INT NOT NULL,
    id_modele        INT NULL,
    code             VARCHAR(30) NOT NULL UNIQUE,
    nom              VARCHAR(150) NOT NULL,
    description      TEXT,
    heures_prevues   DECIMAL(8,2) NOT NULL DEFAULT 0,
    date_debut       DATE NOT NULL,
    date_fin         DATE NOT NULL,
    statut           VARCHAR(30) NOT NULL DEFAULT 'Actif',
    CONSTRAINT ck_projet_heures CHECK (heures_prevues >= 0),
    CONSTRAINT ck_projet_dates  CHECK (date_fin > date_debut),
    CONSTRAINT ck_projet_statut CHECK (statut IN ('Actif', 'EnAttente', 'Complete')),
    CONSTRAINT fk_projet_gestionnaire FOREIGN KEY (id_gestionnaire) REFERENCES utilisateur (id_utilisateur),
    CONSTRAINT fk_projet_modele FOREIGN KEY (id_modele) REFERENCES modele_projet (id_modele)
) ENGINE=InnoDB;

CREATE TABLE tache (
    id_tache         INT AUTO_INCREMENT PRIMARY KEY,
    id_projet        INT NOT NULL,
    id_tache_parent  INT NULL,
    titre            VARCHAR(150) NOT NULL,
    description      TEXT,
    heures_estimees  DECIMAL(7,2) NOT NULL DEFAULT 0,
    statut           VARCHAR(30) NOT NULL DEFAULT 'Active',
    CONSTRAINT ck_tache_heures CHECK (heures_estimees >= 0),
    CONSTRAINT ck_tache_statut CHECK (statut IN ('Active', 'EnAttente', 'EnRevision', 'Fermee')),
    CONSTRAINT fk_tache_projet FOREIGN KEY (id_projet) REFERENCES projet (id_projet) ON DELETE CASCADE,
    CONSTRAINT fk_tache_parent FOREIGN KEY (id_tache_parent) REFERENCES tache (id_tache) ON DELETE CASCADE
) ENGINE=InnoDB;

-- Membres d'un projet (employés qui peuvent y recevoir des tâches).
CREATE TABLE membre_projet (
    id_projet       INT NOT NULL,
    id_utilisateur  INT NOT NULL,
    PRIMARY KEY (id_projet, id_utilisateur),
    CONSTRAINT fk_membre_projet FOREIGN KEY (id_projet) REFERENCES projet (id_projet) ON DELETE CASCADE,
    CONSTRAINT fk_membre_utilisateur FOREIGN KEY (id_utilisateur) REFERENCES utilisateur (id_utilisateur)
) ENGINE=InnoDB;

CREATE TABLE affectation (
    id_affectation    INT AUTO_INCREMENT PRIMARY KEY,
    id_tache          INT NOT NULL,
    id_utilisateur    INT NOT NULL,
    date_affectation  DATE NOT NULL,
    CONSTRAINT fk_affectation_tache FOREIGN KEY (id_tache) REFERENCES tache (id_tache) ON DELETE CASCADE,
    CONSTRAINT fk_affectation_utilisateur FOREIGN KEY (id_utilisateur) REFERENCES utilisateur (id_utilisateur)
) ENGINE=InnoDB;

CREATE TABLE feuille_temps (
    id_feuille                  INT AUTO_INCREMENT PRIMARY KEY,
    id_utilisateur              INT NOT NULL,
    id_gestionnaire_validation  INT NULL,
    debut_semaine               DATE NOT NULL,
    fin_semaine                 DATE NOT NULL,
    statut                      VARCHAR(25) NOT NULL DEFAULT 'Brouillon',
    commentaire_rejet           TEXT NULL,
    date_decision               DATETIME NULL,
    CONSTRAINT ck_feuille_statut CHECK (statut IN ('Brouillon', 'Soumise', 'Approuvee', 'Rejetee')),
    CONSTRAINT ck_feuille_dates CHECK (fin_semaine >= debut_semaine),
    CONSTRAINT fk_feuille_utilisateur FOREIGN KEY (id_utilisateur) REFERENCES utilisateur (id_utilisateur),
    CONSTRAINT fk_feuille_gestionnaire FOREIGN KEY (id_gestionnaire_validation) REFERENCES utilisateur (id_utilisateur)
) ENGINE=InnoDB;

CREATE TABLE saisie_heures (
    id_saisie       INT AUTO_INCREMENT PRIMARY KEY,
    id_affectation  INT NOT NULL,
    id_feuille      INT NOT NULL,
    date_travail    DATE NOT NULL,
    nb_heures       DECIMAL(5,2) NOT NULL,
    description     TEXT,
    CONSTRAINT ck_saisie_heures CHECK (nb_heures >= 0),
    CONSTRAINT fk_saisie_affectation FOREIGN KEY (id_affectation) REFERENCES affectation (id_affectation),
    CONSTRAINT fk_saisie_feuille FOREIGN KEY (id_feuille) REFERENCES feuille_temps (id_feuille) ON DELETE CASCADE
) ENGINE=InnoDB;
