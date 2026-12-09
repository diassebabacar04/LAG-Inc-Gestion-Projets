-- =====================================================================
-- LAG Inc. — Schéma de la base (sprint 5)          Responsable : Almamy
-- MySQL 8 / MariaDB. Rejouable : supprime et recrée la base.
-- Sprint 4 :
--   * utilisateur.id_role peut être NULL : une demande d'inscription
--     = id_role NULL et actif = 0, en attente de l'administrateur.
--   * tache.statut : 5 colonnes du Kanban (AFaire, Prete, EnCours,
--     EnRevue, Terminee). Une nouvelle tâche commence en AFaire.
-- Sprint 5 :
--   * saisie_heures pointe directement sur la tâche (id_tache) : un employé
--     retiré d'une tâche garde ses heures passées (US-16).
--   * une seule feuille de temps par employé et par semaine.
--   * supprimer un gabarit ne touche pas les projets créés avec (US-19).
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
    id_role            INT NULL,
    nom                VARCHAR(100) NOT NULL,
    prenom             VARCHAR(100) NOT NULL,
    courriel           VARCHAR(255) NOT NULL UNIQUE,
    mot_de_passe_hash  VARCHAR(255) NOT NULL,
    actif              BOOLEAN NOT NULL DEFAULT FALSE,
    CONSTRAINT fk_utilisateur_role FOREIGN KEY (id_role) REFERENCES role (id_role)
) ENGINE=InnoDB;

CREATE TABLE modele_projet (
    id_modele    INT AUTO_INCREMENT PRIMARY KEY,
    nom          VARCHAR(150) NOT NULL UNIQUE,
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
    CONSTRAINT fk_projet_modele FOREIGN KEY (id_modele) REFERENCES modele_projet (id_modele) ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE TABLE tache (
    id_tache         INT AUTO_INCREMENT PRIMARY KEY,
    id_projet        INT NOT NULL,
    id_tache_parent  INT NULL,
    titre            VARCHAR(150) NOT NULL,
    description      TEXT,
    heures_estimees  DECIMAL(7,2) NOT NULL DEFAULT 0,
    statut           VARCHAR(30) NOT NULL DEFAULT 'AFaire',
    CONSTRAINT ck_tache_heures CHECK (heures_estimees >= 0),
    CONSTRAINT ck_tache_statut CHECK (statut IN ('AFaire', 'Prete', 'EnCours', 'EnRevue', 'Terminee')),
    CONSTRAINT fk_tache_projet FOREIGN KEY (id_projet) REFERENCES projet (id_projet) ON DELETE CASCADE,
    CONSTRAINT fk_tache_parent FOREIGN KEY (id_tache_parent) REFERENCES tache (id_tache) ON DELETE CASCADE
) ENGINE=InnoDB;

-- Sprint 4 : un seul employé par tâche (règle appliquée par TacheDao::assigner).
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
    CONSTRAINT uq_feuille_semaine UNIQUE (id_utilisateur, debut_semaine),
    CONSTRAINT fk_feuille_utilisateur FOREIGN KEY (id_utilisateur) REFERENCES utilisateur (id_utilisateur),
    CONSTRAINT fk_feuille_gestionnaire FOREIGN KEY (id_gestionnaire_validation) REFERENCES utilisateur (id_utilisateur)
) ENGINE=InnoDB;

CREATE TABLE saisie_heures (
    id_saisie     INT AUTO_INCREMENT PRIMARY KEY,
    id_feuille    INT NOT NULL,
    id_tache      INT NOT NULL,
    date_travail  DATE NOT NULL,
    nb_heures     DECIMAL(5,2) NOT NULL,
    commentaire   VARCHAR(200),
    CONSTRAINT ck_saisie_heures CHECK (nb_heures > 0 AND nb_heures <= 24),
    CONSTRAINT uq_saisie UNIQUE (id_feuille, id_tache, date_travail),
    CONSTRAINT fk_saisie_feuille FOREIGN KEY (id_feuille) REFERENCES feuille_temps (id_feuille) ON DELETE CASCADE,
    CONSTRAINT fk_saisie_tache FOREIGN KEY (id_tache) REFERENCES tache (id_tache) ON DELETE CASCADE
) ENGINE=InnoDB;
