#pragma once
#include <QObject>
#include <QString>

// TESTS : liaison entre l'application et la table UTILISATEUR (issue #47)
// On teste les vraies classes de l'application : UtilisateurDAO et AuthControleur.
// Chaque test tourne dans une transaction annulée à la fin : la base reste propre.
class TestLiaisonUtilisateur : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();   // une seule fois au début : ouvre la connexion
    void init();           // avant chaque test : démarre une transaction
    void cleanup();        // après chaque test : annule la transaction

    // Connexion à la base
    void connexionOuverte();

    // UtilisateurDAO (US-04)
    void daoCreerUtilisateur();
    void daoTrouverParCourriel();
    void daoCourrielExiste();
    void daoCourrielEnDoubleRefuse();
    void daoRoleInexistantRefuse();
    void daoAccentsConserves();

    // AuthControleur : création de compte (US-04, ENF-03)
    void controleurCreerCompte();
    void controleurCompteEnDoubleRefuse();

    // AuthControleur : connexion (US-01, US-05, ENF-04, ENF-07)
    void connexionSelonStatutCompte();
    void connexionMessageGenerique();
    void connexionAdministrateurDeDepart();
    void injectionSqlSansEffet();

private:
    // Change le statut d'un compte directement dans la base.
    // (UtilisateurDAO n'a pas encore de méthode pour ça : elle viendra avec US-05.)
    bool changerStatut(int idUtilisateur, const QString& statut);
};
