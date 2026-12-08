#include "AuthControleur.h"

#include "Session.h"
#include "../dao/UtilisateurDao.h"
#include "../modele/Securite.h"

ResultatConnexion AuthControleur::connecter(const QString& courriel, const QString& motDePasse)
{
    const QString courrielPropre = courriel.trimmed().toLower();
    if (courrielPropre.isEmpty() || motDePasse.isEmpty()) {
        return ResultatConnexion::Echec;
    }

    UtilisateurDao dao;
    const auto utilisateur = dao.trouverParCourriel(courrielPropre);

    if (!dao.derniereErreur().isEmpty())                                  return ResultatConnexion::ErreurBD;
    if (!utilisateur)                                                     return ResultatConnexion::Echec;
    if (!utilisateur->actif)                                              return ResultatConnexion::Echec;
    if (!Securite::verifier(motDePasse, utilisateur->motDePasseHash))     return ResultatConnexion::Echec;

    Session::instance().ouvrir(*utilisateur);
    return ResultatConnexion::Succes;
}

void AuthControleur::deconnecter()
{
    Session::instance().fermer();
}

QString AuthControleur::message(ResultatConnexion resultat)
{
    switch (resultat) {
    case ResultatConnexion::Succes:   return "";
    case ResultatConnexion::Echec:    return "Courriel ou mot de passe invalide.";
    case ResultatConnexion::ErreurBD: return "Impossible de joindre la base de données.";
    }
    return "";
}
