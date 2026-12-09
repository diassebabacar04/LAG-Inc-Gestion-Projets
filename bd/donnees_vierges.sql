-- =====================================================================
-- LAG Inc. - Base vierge (sprint 4)                 Responsable : Almamy
-- A executer apres schema.sql : seulement les 3 roles et l'administrateur.
-- Pour la demo avec exemples, utiliser donnees_demo.sql a la place.
-- =====================================================================

USE lag_gestion;

INSERT INTO role (id_role, nom_role) VALUES
    (1, 'Administrateur'),
    (2, 'Gestionnaire'),
    (3, 'Employe');

INSERT INTO utilisateur (id_utilisateur, id_role, nom, prenom, courriel, mot_de_passe_hash, actif) VALUES
    (1, 1, 'Système', 'Admin', 'admin@lag.com', 'Demo123!', 1);
