#include "ProjetControleur.h"

#include "Session.h"
#include "../dao/ProjetDao.h"

QList<Projet> ProjetControleur::lister()
{
    const Session& s = Session::instance();
    if (!s.estConnecte()) return {};
    if (s.utilisateur().role == Role::Employe) {
        return ProjetDao().listerPourEmploye(s.utilisateur().id);
    }
    return ProjetDao().listerTous();
}

std::optional<Projet> ProjetControleur::ouvrir(int idProjet)
{
    for (const Projet& p : lister()) {
        if (p.id == idProjet) return p;
    }
    return std::nullopt;
}

ResultatProjet ProjetControleur::creer(Projet& projet)
{
    const Session& s = Session::instance();
    if (!s.estConnecte() || s.utilisateur().role != Role::Gestionnaire) return ResultatProjet::NonAutorise;

    projet.code = projet.code.trimmed().toUpper();
    projet.nom = projet.nom.trimmed();
    if (projet.code.isEmpty() || projet.nom.isEmpty()) return ResultatProjet::ChampsManquants;
    if (projet.heuresPrevues < 0)                       return ResultatProjet::HeuresInvalides;
    if (!projet.dateDebut.isValid() || !projet.dateFin.isValid() || projet.dateFin <= projet.dateDebut) {
        return ResultatProjet::DatesInvalides;
    }

    ProjetDao dao;
    const bool existe = dao.codeExiste(projet.code);
    if (!dao.derniereErreur().isEmpty()) return ResultatProjet::ErreurBD;
    if (existe)                          return ResultatProjet::CodeDejaUtilise;

    projet.idGestionnaire = s.utilisateur().id;
    projet.statut = "Actif";
    projet.id = dao.creer(projet);
    return projet.id > 0 ? ResultatProjet::Succes : ResultatProjet::ErreurBD;
}

bool ProjetControleur::estResponsable(const Projet& projet)
{
    const Session& s = Session::instance();
    return s.estConnecte()
        && s.utilisateur().role == Role::Gestionnaire
        && s.utilisateur().id == projet.idGestionnaire;
}

QString ProjetControleur::message(ResultatProjet resultat)
{
    switch (resultat) {
    case ResultatProjet::Succes:          return "Projet créé.";
    case ResultatProjet::NonAutorise:     return "Seul un gestionnaire peut créer un projet.";
    case ResultatProjet::ChampsManquants: return "Le code et le nom du projet sont obligatoires.";
    case ResultatProjet::CodeDejaUtilise: return "Ce code de projet existe déjà.";
    case ResultatProjet::DatesInvalides:  return "La date de fin doit être après la date de début.";
    case ResultatProjet::HeuresInvalides: return "Les heures prévues ne peuvent pas être négatives.";
    case ResultatProjet::ProjetActif:     return "Un projet Actif ne peut pas être supprimé. Changez d'abord son statut.";
    case ResultatProjet::StatutInvalide:  return "Statut inconnu.";
    case ResultatProjet::ErreurBD:        return "Impossible de joindre la base de données.";
    }
    return "";
}

bool ProjetControleur::peutModifier(const Projet& projet)
{
    const Session& s = Session::instance();
    return estResponsable(projet) || (s.estConnecte() && s.utilisateur().role == Role::Administrateur);
}

ResultatProjet ProjetControleur::changerStatut(int idProjet, const QString& statut)
{
    const auto projet = ouvrir(idProjet);
    if (!projet || !peutModifier(*projet)) return ResultatProjet::NonAutorise;
    if (statut != "Actif" && statut != "EnAttente" && statut != "Complete") return ResultatProjet::StatutInvalide;
    return ProjetDao().changerStatut(idProjet, statut) ? ResultatProjet::Succes : ResultatProjet::ErreurBD;
}

ResultatProjet ProjetControleur::supprimer(int idProjet)
{
    const auto projet = ouvrir(idProjet);
    if (!projet || !peutModifier(*projet)) return ResultatProjet::NonAutorise;
    if (projet->statut == "Actif") return ResultatProjet::ProjetActif;
    return ProjetDao().supprimer(idProjet) ? ResultatProjet::Succes : ResultatProjet::ErreurBD;
}
