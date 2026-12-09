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

ResultatCompte UtilisateurControleur::modifier(int id, const QString& nom, const QString& prenom,
                                              const QString& courriel, Role role)
{
    if (!estAdmin()) return ResultatCompte::NonAutorise;

    UtilisateurDao dao;
    const auto actuel = dao.trouver(id);
    if (!actuel || actuel->enAttente) return ResultatCompte::NonAutorise;
    const bool cibleAdmin = actuel->role == Role::Administrateur;
    if (cibleAdmin != (role == Role::Administrateur)) return ResultatCompte::NonAutorise;

    const QString nomPropre = nom.trimmed(), prenomPropre = prenom.trimmed();
    const QString courrielPropre = courriel.trimmed().toLower();
    if (nomPropre.isEmpty() || prenomPropre.isEmpty() || courrielPropre.isEmpty()) return ResultatCompte::ChampsManquants;
    const int arobase = courrielPropre.indexOf('@');
    if (arobase <= 0 || arobase == courrielPropre.size() - 1 || courrielPropre.contains(' ')) {
        return ResultatCompte::CourrielInvalide;
    }
    if (courrielPropre != actuel->courriel && dao.courrielExiste(courrielPropre)) return ResultatCompte::CourrielDejaUtilise;

    return dao.modifier(id, nomPropre, prenomPropre, courrielPropre, role) ? ResultatCompte::Succes
                                                                          : ResultatCompte::ErreurBD;
}

bool UtilisateurControleur::desactiver(int id)
{
    if (!estAdmin() || id == Session::instance().utilisateur().id) return false;
    return UtilisateurDao().desactiver(id);
}

QString UtilisateurControleur::message(ResultatCompte resultat)
{
    switch (resultat) {
    case ResultatCompte::Succes:              return "Compte modifié. Un changement de rôle s'applique à la prochaine connexion.";
    case ResultatCompte::NonAutorise:         return "Modification non permise (le rôle Administrateur ne se donne pas et ne se retire pas).";
    case ResultatCompte::ChampsManquants:     return "Le nom, le prénom et le courriel sont obligatoires.";
    case ResultatCompte::CourrielInvalide:    return "Courriel invalide.";
    case ResultatCompte::CourrielDejaUtilise: return "Ce courriel est déjà utilisé.";
    case ResultatCompte::ErreurBD:            return "Impossible de joindre la base de données.";
    }
    return "";
}
