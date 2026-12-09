#include "UtilisateurControleur.h"

#include "Session.h"
#include "../dao/UtilisateurDao.h"

bool UtilisateurControleur::estAdmin()
{
    const Session& s = Session::instance();
    return s.estConnecte() && s.utilisateur().role == Role::Administrateur && !s.utilisateur().enAttente;
}

QList<Utilisateur> UtilisateurControleur::listerDemandes()
{
    if (!estAdmin()) return {};
    return UtilisateurDao().listerDemandes();
}

QList<Utilisateur> UtilisateurControleur::listerTous()
{
    if (!estAdmin()) return {};
    return UtilisateurDao().listerTous();
}

bool UtilisateurControleur::accepter(int idDemande, Role role)
{
    if (!estAdmin() || role == Role::Administrateur) return false;
    return UtilisateurDao().accepter(idDemande, role);
}

bool UtilisateurControleur::refuser(int idDemande)
{
    if (!estAdmin()) return false;
    return UtilisateurDao().refuser(idDemande);
}
