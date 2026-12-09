#include "AuthControleur.h"

#include "Session.h"
#include "../dao/UtilisateurDao.h"
#include "../modele/Securite.h"

namespace {

QString nettoyerCourriel(const QString& courriel)
{
    return courriel.trimmed().toLower();
}

bool courrielValide(const QString& courriel)
{
    const int arobase = courriel.indexOf('@');
    return arobase > 0 && arobase < courriel.size() - 1 && !courriel.contains(' ');
}

}

ResultatConnexion AuthControleur::connecter(const QString& courriel, const QString& motDePasse)
{
    const QString courrielPropre = nettoyerCourriel(courriel);
    if (courrielPropre.isEmpty() || motDePasse.isEmpty()) {
        return ResultatConnexion::Echec;
    }

    UtilisateurDao dao;
    const auto utilisateur = dao.trouverParCourriel(courrielPropre);

    if (!dao.derniereErreur().isEmpty())                              return ResultatConnexion::ErreurBD;
    if (!utilisateur)                                                 return ResultatConnexion::Echec;
    if (!Securite::verifier(motDePasse, utilisateur->motDePasseHash)) return ResultatConnexion::Echec;
    if (utilisateur->enAttente)                                       return ResultatConnexion::EnAttente;
    if (!utilisateur->actif)                                          return ResultatConnexion::Echec;

    Session::instance().ouvrir(*utilisateur);
    return ResultatConnexion::Succes;
}

void AuthControleur::deconnecter()
{
    Session::instance().fermer();
}

ResultatInscription AuthControleur::inscrire(const QString& nom, const QString& prenom,
                                             const QString& courriel, const QString& motDePasse)
{
    const QString nomPropre = nom.trimmed();
    const QString prenomPropre = prenom.trimmed();
    const QString courrielPropre = nettoyerCourriel(courriel);

    if (nomPropre.isEmpty() || prenomPropre.isEmpty() || courrielPropre.isEmpty() || motDePasse.isEmpty()) {
        return ResultatInscription::ChampsManquants;
    }
    if (!courrielValide(courrielPropre)) return ResultatInscription::CourrielInvalide;

    UtilisateurDao dao;
    const bool existe = dao.courrielExiste(courrielPropre);
    if (!dao.derniereErreur().isEmpty()) return ResultatInscription::ErreurBD;
    if (existe)                          return ResultatInscription::CourrielDejaUtilise;

    const int id = dao.creerDemande(nomPropre, prenomPropre, courrielPropre, Securite::hacher(motDePasse));
    return id > 0 ? ResultatInscription::Succes : ResultatInscription::ErreurBD;
}

QString AuthControleur::message(ResultatConnexion resultat)
{
    switch (resultat) {
    case ResultatConnexion::Succes:    return "";
    case ResultatConnexion::Echec:     return "Courriel ou mot de passe invalide.";
    case ResultatConnexion::EnAttente: return "Compte en attente de validation par l'administrateur.";
    case ResultatConnexion::ErreurBD:  return "Impossible de joindre la base de données.";
    }
    return "";
}

QString AuthControleur::message(ResultatInscription resultat)
{
    switch (resultat) {
    case ResultatInscription::Succes:
        return "Demande envoyée. L'administrateur doit valider votre compte avant la première connexion.";
    case ResultatInscription::ChampsManquants:     return "Tous les champs sont obligatoires.";
    case ResultatInscription::CourrielInvalide:    return "Courriel invalide.";
    case ResultatInscription::CourrielDejaUtilise: return "Ce courriel est déjà utilisé.";
    case ResultatInscription::ErreurBD:            return "Impossible de joindre la base de données.";
    }
    return "";
}
