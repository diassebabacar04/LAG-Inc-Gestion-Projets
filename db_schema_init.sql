-- db_schema_init.sql : création complète de la base LAG Inc.
CREATE DATABASE IF NOT EXISTS lag_gestion_projets_db
  CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE lag_gestion_projets_db;

CREATE TABLE IF NOT EXISTS `ROLE` (
  id_role     INT AUTO_INCREMENT PRIMARY KEY,
  code_role   VARCHAR(20) NOT NULL UNIQUE,
  description VARCHAR(255)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS UTILISATEUR (
  id_utilisateur    INT AUTO_INCREMENT PRIMARY KEY,
  prenom            VARCHAR(50)  NOT NULL,
  nom               VARCHAR(50)  NOT NULL,
  courriel          VARCHAR(100) NOT NULL UNIQUE,
  mot_de_passe_hash VARCHAR(255) NOT NULL,
  id_role           INT NOT NULL,
  statut_compte     ENUM('EN_ATTENTE','ACTIF','DESACTIVE') NOT NULL DEFAULT 'EN_ATTENTE',
  date_creation     DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  id_validateur     INT NULL,
  date_validation   DATETIME NULL,
  FOREIGN KEY (id_role)       REFERENCES `ROLE`(id_role),
  FOREIGN KEY (id_validateur) REFERENCES UTILISATEUR(id_utilisateur)
) ENGINE=InnoDB;

INSERT INTO `ROLE` (code_role, description) VALUES
  ('ADMIN',        'Administrateur système - accès complet'),
  ('GESTIONNAIRE', 'Gestionnaire de projet'),
  ('EMPLOYE',      'Employé / Développeur');

-- Administrateur de départ (mot de passe de démonstration : Admin123!)
INSERT INTO UTILISATEUR (prenom, nom, courriel, mot_de_passe_hash, id_role, statut_compte)
VALUES ('Admin', 'Système', 'admin@lag.com', SHA2('Admin123!', 256), 1, 'ACTIF');

-- Utilisateur MySQL de l'application : remplacer A_REMPLACER par votre propre mot de passe
-- (le même que dans votre config.ini, qui n'est PAS sur GitHub)
CREATE USER IF NOT EXISTS 'lag_app'@'localhost' IDENTIFIED BY 'A_REMPLACER';
GRANT SELECT, INSERT, UPDATE, DELETE ON lag_gestion_projets_db.* TO 'lag_app'@'localhost';