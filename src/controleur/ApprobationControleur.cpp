#include "ApprobationControleur.h"

#include "Session.h"
#include "../dao/TempsDao.h"

QList<FeuilleTemps> ApprobationControleur::aReviser()
{
    const Session& s = Session::instance();
    if (!s.estConnecte() || s.utilisateur().role != Role::Gestionnaire) return {};
    return TempsDao().soumisesPour(s.utilisateur().id);
}

bool ApprobationControleur::aReviserContient(int idFeuille)
{
    for (const FeuilleTemps& f : aReviser()) {
        if (f.id == idFeuille) return true;
    }
    return false;
}

QList<LigneFeuille> ApprobationControleur::detail(int idFeuille)
{
    if (!aReviserContient(idFeuille)) return {};
    const auto f = TempsDao().trouverParId(idFeuille);
    return f ? TempsControleur::lignesDesSaisies(*f) : QList<LigneFeuille>();
}

ResultatApprobation ApprobationControleur::approuver(int idFeuille)
{
    if (!aReviserContient(idFeuille)) return ResultatApprobation::NonAutorise;
    const int moi = Session::instance().utilisateur().id;
    return TempsDao().decider(idFeuille, "Approuvee", moi, "") ? ResultatApprobation::Succes
                                                               : ResultatApprobation::ErreurBD;
}

ResultatApprobation ApprobationControleur::rejeter(int idFeuille, const QString& commentaire)
{
    if (!aReviserContient(idFeuille)) return ResultatApprobation::NonAutorise;
    if (commentaire.trimmed().isEmpty()) return ResultatApprobation::CommentaireManquant;
    const int moi = Session::instance().utilisateur().id;
    return TempsDao().decider(idFeuille, "Rejetee", moi, commentaire.trimmed()) ? ResultatApprobation::Succes
                                                                               : ResultatApprobation::ErreurBD;
}

QString ApprobationControleur::message(ResultatApprobation resultat)
{
    switch (resultat) {
    case ResultatApprobation::Succes:              return "";
    case ResultatApprobation::NonAutorise:         return "Cette feuille n'est pas à réviser par vous.";
    case ResultatApprobation::CommentaireManquant: return "Le commentaire de rejet est obligatoire.";
    case ResultatApprobation::ErreurBD:            return "Impossible de joindre la base de données.";
    }
    return "";
}
