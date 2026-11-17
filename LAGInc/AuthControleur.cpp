#include "AuthControleur.h"
#include "UtilisateurDAO.h"
#include <QCryptographicHash>
#include <QRegularExpression>

// ---------- CONNEXION ----------
bool AuthControleur::connecter(const QString& courriel, const QString& motDePasse,
    Utilisateur& utilisateurConnecte, QString& messageErreur)
{
    QString courrielPropre = courriel.trimmed();

    // 1. Champs obligatoires
    if (courrielPropre.isEmpty() || motDePasse.isEmpty()) {
        messageErreur = "Veuillez entrer votre courriel et votre mot de passe.";
        return false;
    }
    if (!courrielValide(courrielPropre)) {
        messageErreur = "Le format du courriel est invalide.";
        return false;
    }

    // 2. Chercher le compte dans la base
    Utilisateur utilisateur;
    if (!UtilisateurDAO::trouverParCourriel(courrielPropre, utilisateur)) {
        messageErreur = "Courriel ou mot de passe incorrect.";
        return false;
    }

    // 3. Comparer les empreintes (jamais les mots de passe en clair)
    if (hacherMotDePasse(motDePasse) != utilisateur.getMotDePasseHash()) {
        messageErreur = "Courriel ou mot de passe incorrect.";
        return false;
    }

    // 4. Vérifier le statut du compte
    if (utilisateur.getStatutCompte() == "EN_ATTENTE") {
        messageErreur = "Votre compte est en attente de validation par un administrateur.";
        return false;
    }
    if (utilisateur.getStatutCompte() == "DESACTIVE") {
        messageErreur = "Ce compte est désactivé. Contactez un administrateur.";
        return false;
    }

    // Tout est bon : on transmet l'utilisateur connecté à l'appelant
    utilisateurConnecte = utilisateur;
    return true;
}

// ---------- CRÉATION DE COMPTE ----------
bool AuthControleur::creerCompte(const QString& prenom, const QString& nom,
    const QString& courriel, const QString& motDePasse,
    const QString& confirmation, int idRoleDemande,
    QString& messageErreur)
{
    QString prenomPropre = prenom.trimmed();
    QString nomPropre = nom.trimmed();
    QString courrielPropre = courriel.trimmed().toLower();   // courriel toujours en minuscules

    if (prenomPropre.isEmpty() || nomPropre.isEmpty() || courrielPropre.isEmpty()
        || motDePasse.isEmpty() || confirmation.isEmpty()) {
        messageErreur = "Tous les champs sont obligatoires.";
        return false;
    }
    if (!courrielValide(courrielPropre)) {
        messageErreur = "Le format du courriel est invalide.";
        return false;
    }
    if (UtilisateurDAO::courrielExiste(courrielPropre)) {
        messageErreur = "Un compte existe déjà avec ce courriel.";
        return false;
    }
    if (!motDePasseRobuste(motDePasse)) {
        messageErreur = "Le mot de passe doit contenir au moins 8 caractères, "
            "dont une majuscule, une minuscule et un symbole.";
        return false;
    }
    if (motDePasse != confirmation) {
        messageErreur = "Les deux mots de passe ne sont pas identiques.";
        return false;
    }
    // On ne peut pas demander le rôle Administrateur (1) soi-même
    if (idRoleDemande != 2 && idRoleDemande != 3) {
        messageErreur = "Le rôle demandé est invalide.";
        return false;
    }

    // Préparer le nouvel utilisateur
    Utilisateur nouveau;
    nouveau.setPrenom(prenomPropre);
    nouveau.setNom(nomPropre);
    nouveau.setCourriel(courrielPropre);
    nouveau.setMotDePasseHash(hacherMotDePasse(motDePasse));
    nouveau.setIdRole(idRoleDemande);
    nouveau.setStatutCompte("EN_ATTENTE");

    // Demander au DAO de l'enregistrer
    return UtilisateurDAO::creer(nouveau, messageErreur);
}

// ---------- OUTILS ----------
QString AuthControleur::hacherMotDePasse(const QString& motDePasse)
{
    QByteArray empreinte = QCryptographicHash::hash(motDePasse.toUtf8(),
        QCryptographicHash::Sha256);
    return QString(empreinte.toHex());   // 64 caractères hexadécimaux, comme SHA2() de MySQL
}

bool AuthControleur::courrielValide(const QString& courriel)
{
    QRegularExpression format("^[^@\\s]+@[^@\\s]+\\.[^@\\s]+$");
    return format.match(courriel).hasMatch();
}

bool AuthControleur::motDePasseRobuste(const QString& motDePasse)
{
    return motDePasse.length() >= 8
        && motDePasse.contains(QRegularExpression("[A-Z]"))         // une majuscule
        && motDePasse.contains(QRegularExpression("[a-z]"))         // une minuscule
        && motDePasse.contains(QRegularExpression("[^A-Za-z0-9]")); // un symbole
}