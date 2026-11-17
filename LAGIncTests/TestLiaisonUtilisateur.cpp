#include "TestLiaisonUtilisateur.h"
#include "BaseDeDonnees.h"
#include "Utilisateur.h"
#include "UtilisateurDAO.h"
#include "AuthControleur.h"
#include <QtTest>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

// Valeurs du script db_schema_init.sql
static const int ROLE_GESTIONNAIRE = 2;
static const int ROLE_EMPLOYE = 3;
static const int ROLE_INEXISTANT = 999;

// Mot de passe valide pour AuthControleur (8 caractères, majuscule, minuscule, symbole)
static const QString MOT_DE_PASSE = "Motdepasse1!";

// Messages affichés par AuthControleur
static const QString MESSAGE_GENERIQUE = "Courriel ou mot de passe incorrect.";
static const QString MESSAGE_EN_DOUBLE = "Un compte existe déjà avec ce courriel.";

// ---------------------------------------------------------------------------
// Préparation
// ---------------------------------------------------------------------------

void TestLiaisonUtilisateur::initTestCase()
{
    // L'application utilise le pilote ODBC de Qt
    QVERIFY2(QSqlDatabase::isDriverAvailable("QODBC"), "Le pilote QODBC de Qt est introuvable.");

    // On ouvre la connexion avec la même fonction que l'application (lit config.ini)
    QString messageErreur;
    bool ok = BaseDeDonnees::ouvrir(messageErreur);
    QVERIFY2(ok, qPrintable("Connexion impossible : " + messageErreur));
}

void TestLiaisonUtilisateur::init()
{
    QVERIFY2(QSqlDatabase::database().transaction(), "Impossible de démarrer une transaction.");
}

void TestLiaisonUtilisateur::cleanup()
{
    // Tout ce que le test a écrit dans la base est effacé
    QSqlDatabase::database().rollback();
}

bool TestLiaisonUtilisateur::changerStatut(int idUtilisateur, const QString& statut)
{
    QSqlQuery requete;
    requete.prepare("UPDATE UTILISATEUR SET statut_compte = ? WHERE id_utilisateur = ?");
    requete.addBindValue(statut);
    requete.addBindValue(idUtilisateur);
    if (!requete.exec()) {
        return false;
    }
    return requete.numRowsAffected() == 1;
}

// ---------------------------------------------------------------------------
// Connexion à la base
// ---------------------------------------------------------------------------

void TestLiaisonUtilisateur::connexionOuverte()
{
    QVERIFY(QSqlDatabase::database().isOpen());

    QSqlQuery requete("SELECT 1");
    QVERIFY(requete.next());
    QCOMPARE(requete.value(0).toInt(), 1);
}

// ---------------------------------------------------------------------------
// UtilisateurDAO
// ---------------------------------------------------------------------------

// Le DAO enregistre un utilisateur et récupère son id
void TestLiaisonUtilisateur::daoCreerUtilisateur()
{
    Utilisateur nouveau;
    nouveau.setPrenom("Test");
    nouveau.setNom("Creation");
    nouveau.setCourriel("test47.creer@lag.test");
    nouveau.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));
    nouveau.setIdRole(ROLE_EMPLOYE);

    QString messageErreur;
    bool ok = UtilisateurDAO::creer(nouveau, messageErreur);
    QVERIFY2(ok, qPrintable("Insertion refusée : " + messageErreur));
    QVERIFY2(nouveau.getId() > 0, "Le DAO n'a pas récupéré l'id attribué par MySQL.");
}

// Ce que le DAO relit est identique à ce qu'il a écrit
void TestLiaisonUtilisateur::daoTrouverParCourriel()
{
    Utilisateur nouveau;
    nouveau.setPrenom("Test");
    nouveau.setNom("Lecture");
    nouveau.setCourriel("test47.lecture@lag.test");
    nouveau.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));
    nouveau.setIdRole(ROLE_GESTIONNAIRE);

    QString messageErreur;
    QVERIFY2(UtilisateurDAO::creer(nouveau, messageErreur), qPrintable(messageErreur));

    Utilisateur lu;
    QVERIFY2(UtilisateurDAO::trouverParCourriel("test47.lecture@lag.test", lu),
             "L'utilisateur inséré est introuvable.");

    QCOMPARE(lu.getId(), nouveau.getId());
    QCOMPARE(lu.getPrenom(), QString("Test"));
    QCOMPARE(lu.getNom(), QString("Lecture"));
    QCOMPARE(lu.getCourriel(), QString("test47.lecture@lag.test"));
    QCOMPARE(lu.getMotDePasseHash(), nouveau.getMotDePasseHash());
    QCOMPARE(lu.getIdRole(), ROLE_GESTIONNAIRE);
    QCOMPARE(lu.getStatutCompte(), QString("EN_ATTENTE"));
}

void TestLiaisonUtilisateur::daoCourrielExiste()
{
    Utilisateur nouveau;
    nouveau.setPrenom("Test");
    nouveau.setNom("Existe");
    nouveau.setCourriel("test47.existe@lag.test");
    nouveau.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));

    QString messageErreur;
    QVERIFY2(UtilisateurDAO::creer(nouveau, messageErreur), qPrintable(messageErreur));

    QVERIFY(UtilisateurDAO::courrielExiste("test47.existe@lag.test"));
    QVERIFY(!UtilisateurDAO::courrielExiste("test47.personne@lag.test"));
}

// La contrainte UNIQUE de la base bloque un 2e compte avec le même courriel
void TestLiaisonUtilisateur::daoCourrielEnDoubleRefuse()
{
    Utilisateur premier;
    premier.setPrenom("Test");
    premier.setNom("Premier");
    premier.setCourriel("test47.double@lag.test");
    premier.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));

    QString messageErreur;
    QVERIFY2(UtilisateurDAO::creer(premier, messageErreur), qPrintable(messageErreur));

    Utilisateur second;
    second.setPrenom("Test");
    second.setNom("Second");
    second.setCourriel("test47.double@lag.test");
    second.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));

    QVERIFY2(!UtilisateurDAO::creer(second, messageErreur),
             "Un 2e compte avec le même courriel a été accepté par la base.");
}

// La clé étrangère id_role bloque un rôle qui n'existe pas
void TestLiaisonUtilisateur::daoRoleInexistantRefuse()
{
    Utilisateur nouveau;
    nouveau.setPrenom("Test");
    nouveau.setNom("Role");
    nouveau.setCourriel("test47.role@lag.test");
    nouveau.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));
    nouveau.setIdRole(ROLE_INEXISTANT);

    QString messageErreur;
    QVERIFY2(!UtilisateurDAO::creer(nouveau, messageErreur),
             "Un utilisateur avec un rôle inexistant a été accepté par la base.");
}

// Les accents passent sans être abîmés (ODBC + utf8mb4)
void TestLiaisonUtilisateur::daoAccentsConserves()
{
    // Écrit avec des codes de caractères pour ne pas dépendre de l'encodage du fichier source
    QString nom = QString("L") + QChar(0x00F4);                                              // Lô
    QString prenom = QString(QChar(0x00C9)) + QString("lo") + QChar(0x00EF) + QString("se");  // Éloïse

    Utilisateur nouveau;
    nouveau.setPrenom(prenom);
    nouveau.setNom(nom);
    nouveau.setCourriel("test47.accents@lag.test");
    nouveau.setMotDePasseHash(AuthControleur::hacherMotDePasse(MOT_DE_PASSE));

    QString messageErreur;
    QVERIFY2(UtilisateurDAO::creer(nouveau, messageErreur), qPrintable(messageErreur));

    Utilisateur lu;
    QVERIFY(UtilisateurDAO::trouverParCourriel("test47.accents@lag.test", lu));
    QCOMPARE(lu.getNom(), nom);
    QCOMPARE(lu.getPrenom(), prenom);
}

// ---------------------------------------------------------------------------
// AuthControleur : création de compte
// ---------------------------------------------------------------------------

// Le formulaire d'inscription crée bien le compte dans la base
void TestLiaisonUtilisateur::controleurCreerCompte()
{
    QString messageErreur;
    bool ok = AuthControleur::creerCompte("Test", "Controleur", "Test47.Controleur@LAG.test",
                                          MOT_DE_PASSE, MOT_DE_PASSE, ROLE_EMPLOYE, messageErreur);
    QVERIFY2(ok, qPrintable("Création refusée : " + messageErreur));

    // Le courriel est enregistré en minuscules
    Utilisateur lu;
    QVERIFY2(UtilisateurDAO::trouverParCourriel("test47.controleur@lag.test", lu),
             "Le compte créé est introuvable (le courriel devrait être en minuscules).");

    QCOMPARE(lu.getStatutCompte(), QString("EN_ATTENTE"));
    QCOMPARE(lu.getIdRole(), ROLE_EMPLOYE);

    // Le mot de passe n'est jamais stocké en clair (ENF-03) : empreinte SHA-256 de 64 caractères
    QVERIFY(lu.getMotDePasseHash() != MOT_DE_PASSE);
    QCOMPARE(lu.getMotDePasseHash().length(), 64);
    QCOMPARE(lu.getMotDePasseHash(), AuthControleur::hacherMotDePasse(MOT_DE_PASSE));
}

void TestLiaisonUtilisateur::controleurCompteEnDoubleRefuse()
{
    QString messageErreur;
    QVERIFY2(AuthControleur::creerCompte("Test", "Double", "test47.doublon@lag.test",
                                         MOT_DE_PASSE, MOT_DE_PASSE, ROLE_EMPLOYE, messageErreur),
             qPrintable(messageErreur));

    messageErreur.clear();
    bool ok = AuthControleur::creerCompte("Test", "Double", "test47.doublon@lag.test",
                                          MOT_DE_PASSE, MOT_DE_PASSE, ROLE_EMPLOYE, messageErreur);
    QVERIFY(!ok);
    QCOMPARE(messageErreur, MESSAGE_EN_DOUBLE);
}

// ---------------------------------------------------------------------------
// AuthControleur : connexion
// ---------------------------------------------------------------------------

// EN_ATTENTE : refusé, ACTIF : accepté, DESACTIVE : refusé
void TestLiaisonUtilisateur::connexionSelonStatutCompte()
{
    QString courriel = "test47.statut@lag.test";
    QString messageErreur;
    QVERIFY2(AuthControleur::creerCompte("Test", "Statut", courriel,
                                         MOT_DE_PASSE, MOT_DE_PASSE, ROLE_EMPLOYE, messageErreur),
             qPrintable(messageErreur));

    Utilisateur lu;
    QVERIFY(UtilisateurDAO::trouverParCourriel(courriel, lu));
    int id = lu.getId();

    // 1. Compte en attente de validation
    Utilisateur connecte;
    QVERIFY(!AuthControleur::connecter(courriel, MOT_DE_PASSE, connecte, messageErreur));

    // 2. Compte activé
    QVERIFY(changerStatut(id, "ACTIF"));
    messageErreur.clear();
    bool ok = AuthControleur::connecter(courriel, MOT_DE_PASSE, connecte, messageErreur);
    QVERIFY2(ok, qPrintable("Connexion refusée : " + messageErreur));
    QCOMPARE(connecte.getId(), id);
    QCOMPARE(connecte.getCourriel(), courriel);

    // 3. Compte désactivé (US-01 critère 1)
    QVERIFY(changerStatut(id, "DESACTIVE"));
    QVERIFY(!AuthControleur::connecter(courriel, MOT_DE_PASSE, connecte, messageErreur));
}

// Le message ne révèle pas si le compte existe (ENF-07)
void TestLiaisonUtilisateur::connexionMessageGenerique()
{
    QString courriel = "test47.generique@lag.test";
    QString messageErreur;
    QVERIFY2(AuthControleur::creerCompte("Test", "Generique", courriel,
                                         MOT_DE_PASSE, MOT_DE_PASSE, ROLE_EMPLOYE, messageErreur),
             qPrintable(messageErreur));

    Utilisateur lu;
    QVERIFY(UtilisateurDAO::trouverParCourriel(courriel, lu));
    QVERIFY(changerStatut(lu.getId(), "ACTIF"));

    Utilisateur connecte;

    // Mauvais mot de passe sur un compte qui existe
    QString messageMauvaisMotDePasse;
    QVERIFY(!AuthControleur::connecter(courriel, "Mauvais1!", connecte, messageMauvaisMotDePasse));

    // Courriel qui n'existe pas
    QString messageCompteInconnu;
    QVERIFY(!AuthControleur::connecter("test47.inconnu@lag.test", MOT_DE_PASSE, connecte, messageCompteInconnu));

    QCOMPARE(messageMauvaisMotDePasse, MESSAGE_GENERIQUE);
    QCOMPARE(messageCompteInconnu, MESSAGE_GENERIQUE);
}

// L'administrateur créé par le script SQL peut se connecter :
// vérifie que SHA2() de MySQL et le hachage de Qt donnent la même empreinte.
void TestLiaisonUtilisateur::connexionAdministrateurDeDepart()
{
    Utilisateur connecte;
    QString messageErreur;
    bool ok = AuthControleur::connecter("admin@lag.com", "Admin123!", connecte, messageErreur);
    QVERIFY2(ok, qPrintable("L'administrateur du script SQL ne peut pas se connecter : " + messageErreur));
    QCOMPARE(connecte.getIdRole(), 1);
}

// Une tentative d'injection SQL ne trouve aucun compte (ENF-04)
void TestLiaisonUtilisateur::injectionSqlSansEffet()
{
    QString injection = "' OR '1'='1";

    Utilisateur lu;
    QVERIFY(!UtilisateurDAO::trouverParCourriel(injection, lu));
    QVERIFY(!UtilisateurDAO::courrielExiste(injection));

    Utilisateur connecte;
    QString messageErreur;
    // Sans espaces, pour passer la validation du format et atteindre vraiment la base
    QVERIFY(!AuthControleur::connecter("x@x.x'OR'1'='1", MOT_DE_PASSE, connecte, messageErreur));
}

QTEST_GUILESS_MAIN(TestLiaisonUtilisateur)
