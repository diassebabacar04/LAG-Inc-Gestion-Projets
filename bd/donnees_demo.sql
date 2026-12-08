-- =====================================================================
-- LAG Inc. — Données de démonstration (sprint 3, #46) Responsable : Almamy
-- À exécuter après schema.sql. Mot de passe des 5 comptes : Demo123!
-- (stocké tel quel au sprint 3, sans hachage : écart à ENF-03).
-- =====================================================================

USE lag_gestion;

INSERT INTO role (id_role, nom_role) VALUES
    (1, 'Administrateur'),
    (2, 'Gestionnaire'),
    (3, 'Employe');

-- Les 5 comptes du mockup « Gestion des utilisateurs ».
INSERT INTO utilisateur (id_utilisateur, id_role, nom, prenom, courriel, mot_de_passe_hash, actif) VALUES
    (1, 1, 'Système',    'Admin',   'admin@lag.com',      'Demo123!', 1),
    (2, 2, 'Diasse',     'Babacar', 'bdiasse@lag.com',    'Demo123!', 1),
    (3, 2, 'Lô',         'Bamba',   'blo@lag.com',        'Demo123!', 1),
    (4, 3, 'Sylla',      'Almamy',  'asylla@lag.com',     'Demo123!', 1),
    (5, 3, 'Ben Brahim', 'Aziz',    'abenbrahim@lag.com', 'Demo123!', 0);

INSERT INTO projet (id_projet, id_gestionnaire, code, nom, description, heures_prevues, date_debut, date_fin, statut) VALUES
    (1, 2, 'PRJ-001', 'Site Web client',    'Refonte du site Web d''un client', 120, '2026-09-15', '2026-12-15', 'Actif'),
    (2, 3, 'PRJ-002', 'Application mobile', 'Application mobile de suivi',      200, '2026-10-01', '2027-03-31', 'EnAttente'),
    (3, 3, 'PRJ-003', 'Migration serveur',  'Migration vers un nouveau serveur', 80, '2026-06-01', '2026-09-30', 'Complete');

INSERT INTO membre_projet (id_projet, id_utilisateur) VALUES
    (1, 4),
    (2, 4);

-- Tâches sur 3 niveaux (figure 3 du rapport du sprint 1).
INSERT INTO tache (id_tache, id_projet, id_tache_parent, titre, description, heures_estimees, statut) VALUES
    (1, 1, NULL, 'Conception',          'Analyse et maquettes',     30, 'Fermee'),
    (2, 1, 1,    'Maquettes',           'Maquettes des écrans',     15, 'Fermee'),
    (3, 1, 2,    'Écran de connexion',  'Maquette de la connexion',  5, 'Fermee'),
    (4, 1, 1,    'Base de données',     'Modèle de données',        15, 'EnRevision'),
    (5, 1, NULL, 'Développement',       'Programmation',            70, 'Active'),
    (6, 1, 5,    'Interface',           'Écrans Qt',                35, 'Active'),
    (7, 1, 5,    'Logique d''affaires', 'Contrôleurs et DAO',       35, 'EnAttente'),
    (8, 2, NULL, 'Maquettes mobiles',   'Écrans de l''application', 25, 'Active');

INSERT INTO affectation (id_affectation, id_tache, id_utilisateur, date_affectation) VALUES
    (1, 4, 4, '2026-09-20'),
    (2, 6, 4, '2026-10-01');

-- Une feuille de temps soumise par A. Sylla.
INSERT INTO feuille_temps (id_feuille, id_utilisateur, debut_semaine, fin_semaine, statut) VALUES
    (1, 4, '2026-11-16', '2026-11-22', 'Soumise');

INSERT INTO saisie_heures (id_affectation, id_feuille, date_travail, nb_heures, description) VALUES
    (1, 1, '2026-11-16', 4, 'Modèle de données'),
    (2, 1, '2026-11-17', 6, 'Écran de connexion'),
    (2, 1, '2026-11-18', 5, NULL);
