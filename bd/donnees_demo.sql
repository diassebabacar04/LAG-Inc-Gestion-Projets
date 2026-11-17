-- =====================================================================
-- LAG Inc. — Application de gestion de projets
-- bd/donnees_demo.sql — Données de démonstration (fictives)
--
-- Responsable : Almamy Sylla — Issue #46 (Sprint 3)
-- À lancer APRÈS bd/schema.sql. Peut être relancé seul : il vide
-- d'abord toutes les tables, puis remet les mêmes données.
--
-- Cohérence avec les autres membres (plan commun du sprint 3) :
--   - Aziz  (#44) : UtilisateurDao::trouverParCourriel lit
--                   id_utilisateur, nom, prenom, courriel,
--                   mot_de_passe_hash, actif + role.nom_role.
--                   Hash bcrypt de « Demo123! » (à remplacer par celui
--                   fourni par Aziz jeudi 19 si sa bibliothèque l'exige).
--   - Bamba (#47) : les 6 cas de tests/test_liaison_bd utilisent
--                   admin@lag.com, asylla@lag.com, abenbrahim@lag.com
--                   (inactif) et un courriel inexistant.
--   - Babacar (#45) : chaque écran a des données à afficher.
-- =====================================================================

SET NAMES utf8mb4;
USE lag_gestion;

SET FOREIGN_KEY_CHECKS = 0;
TRUNCATE TABLE saisie_heures;
TRUNCATE TABLE feuille_temps;
TRUNCATE TABLE affectation;
TRUNCATE TABLE tache;
TRUNCATE TABLE projet;
TRUNCATE TABLE modele_tache;
TRUNCATE TABLE modele_projet;
TRUNCATE TABLE utilisateur;
TRUNCATE TABLE role;
SET FOREIGN_KEY_CHECKS = 1;

-- ---------------------------------------------------------------------
-- Rôles (valeurs exactes de « Contrats communs » — sans accent)
-- ---------------------------------------------------------------------
INSERT INTO role (id_role, nom_role) VALUES
    (1, 'Administrateur'),
    (2, 'Gestionnaire'),
    (3, 'Employe');

-- ---------------------------------------------------------------------
-- Comptes de démonstration — mot de passe de tous : Demo123!
-- (hash bcrypt, coût 12 ; jamais le mot de passe en clair)
-- ---------------------------------------------------------------------
SET @hash_demo = '$2b$12$vf6QBsECYFEfPTzMd.3pQ.atrqlBtXDn82noCOlY6B0dSsCNFz7dC';

INSERT INTO utilisateur (id_utilisateur, id_role, nom, prenom, courriel, mot_de_passe_hash, actif) VALUES
    (1, 1, 'Admin',      'Système', 'admin@lag.com',      @hash_demo, TRUE),   -- Accueil Utilisateurs
    (2, 2, 'Diasse',     'Babacar', 'bdiasse@lag.com',    @hash_demo, TRUE),   -- Accueil Projets
    (3, 2, 'Lô',         'Bamba',   'blo@lag.com',        @hash_demo, TRUE),   -- Projets d'un autre gestionnaire
    (4, 3, 'Sylla',      'Almamy',  'asylla@lag.com',     @hash_demo, TRUE),   -- Accueil Mes tâches
    (5, 3, 'Ben Brahim', 'Aziz',    'abenbrahim@lag.com', @hash_demo, FALSE);  -- Compte désactivé (US-01)

-- ---------------------------------------------------------------------
-- Gabarit (modele_projet / modele_tache)
-- ---------------------------------------------------------------------
INSERT INTO modele_projet (id_modele, nom, description) VALUES
    (1, 'Projet web standard', 'Étapes habituelles d''un projet de site web.');

INSERT INTO modele_tache (id_modele_tache, id_modele, id_parent_modele_tache, titre, heures_estimees) VALUES
    (1, 1, NULL, 'Analyse',             30.00),
    (2, 1, NULL, 'Conception',          40.00),
    (3, 1, 2,    'Maquettes',           20.00),
    (4, 1, 2,    'Validation client',    4.00),
    (5, 1, NULL, 'Développement',      100.00),
    (6, 1, NULL, 'Tests et livraison',  30.00);

-- ---------------------------------------------------------------------
-- Projets du mockup (statuts : Actif, EnAttente, Complete)
-- PRJ-001 est créé à partir du gabarit 1.
-- ---------------------------------------------------------------------
INSERT INTO projet (id_projet, id_gestionnaire, id_modele, code, nom, description, heures_prevues, date_debut, date_fin, statut) VALUES
    (1, 2, 1,    'PRJ-001', 'Refonte du portail client',
        'Nouvelle version du portail web des clients.',          220.00, '2026-09-01', '2027-01-31', 'Actif'),
    (2, 2, NULL, 'PRJ-002', 'Migration des serveurs',
        'Passage des serveurs internes vers une nouvelle salle.', 80.00, '2026-11-02', '2027-03-31', 'EnAttente'),
    (3, 3, NULL, 'PRJ-003', 'Application mobile de suivi',
        'Application de suivi des livraisons pour les clients.',  30.00, '2026-03-02', '2026-10-30', 'Complete');

-- ---------------------------------------------------------------------
-- Tâches sur 3 niveaux (tâche > sous-tâche > sous-sous-tâche)
-- Statuts : Active, EnAttente, EnRevision, Fermee (une colonne Kanban chacun)
-- ---------------------------------------------------------------------
INSERT INTO tache (id_tache, id_projet, id_tache_parent, titre, description, heures_estimees, statut) VALUES
    -- PRJ-001 — niveau 1
    (1, 1, NULL, 'Analyse des besoins',        'Recueillir les besoins des clients.', 40.00,  'Fermee'),
    (2, 1, NULL, 'Conception de l''interface', 'Maquettes et parcours utilisateur.',  60.00,  'Active'),
    (3, 1, NULL, 'Développement',              'Programmation du nouveau portail.',   120.00, 'EnAttente'),
    -- PRJ-001 — niveau 2 (sous-tâches de « Conception de l'interface »)
    (4, 1, 2,    'Maquettes des écrans',       NULL, 24.00, 'EnRevision'),
    (5, 1, 2,    'Charte graphique',           NULL, 16.00, 'Active'),
    -- PRJ-001 — niveau 3 (sous-sous-tâches de « Maquettes des écrans »)
    (6, 1, 4,    'Écran de connexion',         NULL, 6.00,  'Fermee'),
    (7, 1, 4,    'Écran du tableau de bord',   NULL, 10.00, 'Active'),
    -- PRJ-002
    (8, 2, NULL, 'Inventaire des serveurs',    'Lister le matériel à déplacer.', 20.00, 'EnAttente'),
    -- PRJ-003 (projet complété)
    (9, 3, NULL, 'Publication sur les magasins', NULL, 30.00, 'Fermee');

-- ---------------------------------------------------------------------
-- Affectations : asylla travaille sur PRJ-001, PRJ-002 et PRJ-003
-- (ses projets se déduisent de ces affectations)
-- ---------------------------------------------------------------------
INSERT INTO affectation (id_affectation, id_tache, id_utilisateur, date_affectation) VALUES
    (1, 5, 4, '2026-11-02'),
    (2, 7, 4, '2026-10-12'),
    (3, 8, 4, '2026-11-02'),
    (4, 9, 4, '2026-09-01'),
    (5, 6, 5, '2026-10-01');

-- ---------------------------------------------------------------------
-- Feuilles de temps d'asylla
--   - semaine du 9 nov. : Soumise -> visible dans « Approbations » (bdiasse)
--   - semaine du 16 nov. : Brouillon -> visible dans « Feuille de temps »
-- ---------------------------------------------------------------------
INSERT INTO feuille_temps (id_feuille, id_utilisateur, id_gestionnaire_validation, debut_semaine, fin_semaine, statut, commentaire_rejet, date_decision) VALUES
    (1, 4, 2,    '2026-11-09', '2026-11-15', 'Soumise',   NULL, NULL),
    (2, 4, NULL, '2026-11-16', '2026-11-22', 'Brouillon', NULL, NULL);

INSERT INTO saisie_heures (id_affectation, id_feuille, date_travail, nb_heures, description) VALUES
    (1, 1, '2026-11-09', 7.50, 'Palette de couleurs'),
    (1, 1, '2026-11-10', 6.00, NULL),
    (2, 1, '2026-11-11', 8.00, 'Widgets du tableau de bord'),
    (2, 1, '2026-11-12', 7.00, NULL),
    (3, 1, '2026-11-13', 4.00, 'Début de l''inventaire'),
    (1, 2, '2026-11-16', 3.50, NULL);
