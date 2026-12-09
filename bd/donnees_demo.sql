-- =====================================================================
-- LAG Inc. — Données de démonstration (sprint 4)     Responsable : Almamy
-- À exécuter après schema.sql. Mot de passe de tous les comptes : Demo123!
-- (stocké tel quel pour le sprint 4, sans hachage).
-- =====================================================================

USE lag_gestion;

INSERT INTO role (id_role, nom_role) VALUES
    (1, 'Administrateur'),
    (2, 'Gestionnaire'),
    (3, 'Employe');

-- Un seul administrateur (rapport du sprint 1).
-- Karim Ndiaye : demande d'inscription en attente (id_role NULL, actif 0).
INSERT INTO utilisateur (id_utilisateur, id_role, nom, prenom, courriel, mot_de_passe_hash, actif) VALUES
    (1, 1,    'Système',    'Admin',   'admin@lag.com',      'Demo123!', 1),
    (2, 2,    'Diasse',     'Babacar', 'bdiasse@lag.com',    'Demo123!', 1),
    (3, 2,    'Lô',         'Bamba',   'blo@lag.com',        'Demo123!', 1),
    (4, 3,    'Sylla',      'Almamy',  'asylla@lag.com',     'Demo123!', 1),
    (5, 3,    'Ben Brahim', 'Aziz',    'abenbrahim@lag.com', 'Demo123!', 0),
    (6, 3,    'Diop',       'Fatou',   'fdiop@lag.com',      'Demo123!', 1),
    (7, NULL, 'Ndiaye',     'Karim',   'kndiaye@lag.com',    'Demo123!', 0);

INSERT INTO projet (id_projet, id_gestionnaire, code, nom, description, heures_prevues, date_debut, date_fin, statut) VALUES
    (1, 2, 'PRJ-001', 'Site Web client',    'Refonte du site Web d''un client', 120, '2026-09-15', '2026-12-15', 'Actif'),
    (2, 3, 'PRJ-002', 'Application mobile', 'Application mobile de suivi',      200, '2026-10-01', '2027-03-31', 'EnAttente'),
    (3, 3, 'PRJ-003', 'Migration serveur',  'Migration vers un nouveau serveur', 80, '2026-06-01', '2026-09-30', 'Complete');

-- Arbre de la figure 3 du rapport du sprint 1, réparti dans les 5 colonnes du Kanban.
INSERT INTO tache (id_tache, id_projet, id_tache_parent, titre, description, heures_estimees, statut) VALUES
    (1, 1, NULL, 'Conception',          'Analyse et maquettes',       30, 'Terminee'),
    (2, 1, 1,    'Maquettes',           'Maquettes des écrans',       15, 'Terminee'),
    (3, 1, 2,    'Écran de connexion',  'Maquette de la connexion',    5, 'Terminee'),
    (4, 1, 1,    'Base de données',     'Modèle de données',          15, 'EnRevue'),
    (5, 1, NULL, 'Développement',       'Programmation',              70, 'EnCours'),
    (6, 1, 5,    'Interface',           'Écrans Qt',                  35, 'EnCours'),
    (7, 1, 5,    'Logique d''affaires', 'Contrôleurs et DAO',         35, 'Prete'),
    (8, 1, NULL, 'Tests',               'Tests de l''application',    20, 'AFaire'),
    (9, 2, NULL, 'Maquettes mobiles',   'Écrans de l''application',   25, 'AFaire');

INSERT INTO affectation (id_tache, id_utilisateur, date_affectation) VALUES
    (2, 4, '2026-09-16'),
    (3, 4, '2026-09-16'),
    (4, 4, '2026-09-20'),
    (6, 6, '2026-10-01'),
    (7, 4, '2026-10-01'),
    (8, 6, '2026-10-15'),
    (9, 6, '2026-10-02');
