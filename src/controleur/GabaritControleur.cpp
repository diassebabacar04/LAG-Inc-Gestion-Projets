#include "GabaritControleur.h"

#include <QMap>
#include "Session.h"
#include "TacheControleur.h"
#include "../dao/GabaritDao.h"
#include "../dao/ProjetDao.h"
#include "../dao/TacheDao.h"

bool GabaritControleur::estGestionnaire()
{
    const Session& s = Session::instance();
    return s.estConnecte() && s.utilisateur().role == Role::Gestionnaire;
}

QList<Gabarit> GabaritControleur::lister()
{
    if (!estGestionnaire()) return {};
    return GabaritDao().lister();
}

QList<TacheGabarit> GabaritControleur::apercu(int idModele)
{
    if (!estGestionnaire()) return {};
    return GabaritDao().taches(idModele);
}

ResultatGabarit GabaritControleur::enregistrerProjet(int idProjet, const QString& nom)
{
    const auto projet = ProjetControleur().ouvrir(idProjet);
    if (!projet || !ProjetControleur::estResponsable(*projet)) return ResultatGabarit::NonAutorise;
    const QString nomPropre = nom.trimmed();
    if (nomPropre.isEmpty()) return ResultatGabarit::NomManquant;

    GabaritDao dao;
    if (dao.nomExiste(nomPropre)) return ResultatGabarit::NomDejaUtilise;

    QList<TacheGabarit> taches;
    for (const Tache& t : TacheDao().listerParProjet(idProjet)) {   // triées par id : parent d'abord
        TacheGabarit g;
        g.id = t.id;
        g.idParent = t.idParent;
        g.titre = t.titre;
        g.heuresEstimees = t.heuresEstimees;
        taches.append(g);
    }
    if (taches.isEmpty()) return ResultatGabarit::ProjetVide;

    const QString description = "Créé à partir de " + projet->code + " — " + projet->nom;
    return dao.creer(nomPropre, description, taches) > 0 ? ResultatGabarit::Succes : ResultatGabarit::ErreurBD;
}

ResultatProjet GabaritControleur::creerProjet(int idModele, Projet& projet)
{
    if (!estGestionnaire()) return ResultatProjet::NonAutorise;
    const QList<TacheGabarit> taches = GabaritDao().taches(idModele);

    const ResultatProjet r = ProjetControleur().creer(projet);
    if (r != ResultatProjet::Succes) return r;
    ProjetDao().lierGabarit(projet.id, idModele);

    QMap<int, int> nouveauxId;   // id de la tâche du gabarit -> id de la nouvelle tâche
    TacheDao dao;
    for (const TacheGabarit& g : taches) {
        Tache t;
        t.idProjet = projet.id;
        t.idParent = g.idParent ? nouveauxId.value(g.idParent) : 0;
        t.titre = g.titre;
        t.heuresEstimees = g.heuresEstimees;
        t.statut = StatutTache::AFaire;
        nouveauxId.insert(g.id, dao.creer(t));
    }
    return ResultatProjet::Succes;
}

ResultatGabarit GabaritControleur::supprimer(int idModele, const QString& nomTape)
{
    if (!estGestionnaire()) return ResultatGabarit::NonAutorise;
    GabaritDao dao;
    for (const Gabarit& g : dao.lister()) {
        if (g.id != idModele) continue;
        if (g.nom != nomTape) return ResultatGabarit::NomDifferent;
        return dao.supprimer(idModele) ? ResultatGabarit::Succes : ResultatGabarit::ErreurBD;
    }
    return ResultatGabarit::ErreurBD;
}

QString GabaritControleur::message(ResultatGabarit resultat)
{
    switch (resultat) {
    case ResultatGabarit::Succes:         return "";
    case ResultatGabarit::NonAutorise:    return "Seul le gestionnaire responsable peut faire cette action.";
    case ResultatGabarit::NomManquant:    return "Le nom du gabarit est obligatoire.";
    case ResultatGabarit::NomDejaUtilise: return "Un gabarit porte déjà ce nom.";
    case ResultatGabarit::NomDifferent:   return "Le nom tapé ne correspond pas exactement au nom du gabarit. Rien n'a été supprimé.";
    case ResultatGabarit::ProjetVide:     return "Ce projet n'a aucune tâche à enregistrer.";
    case ResultatGabarit::ErreurBD:       return "Impossible de joindre la base de données.";
    }
    return "";
}
