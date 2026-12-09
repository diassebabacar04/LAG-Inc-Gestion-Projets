#pragma once

#include <optional>
#include <QDate>
#include <QList>
#include <QMap>
#include <QString>
#include "../modele/FeuilleTemps.h"

// Seul endroit qui lit et écrit feuille_temps et saisie_heures. Requêtes préparées seulement.
class TempsDao {
public:
    // Feuilles.
    std::optional<FeuilleTemps> trouver(int idEmploye, const QDate& lundi);
    std::optional<FeuilleTemps> trouverParId(int idFeuille);
    int creerFeuille(int idEmploye, const QDate& lundi);              // id, 0 si erreur
    bool changerStatut(int idFeuille, const QString& statut);         // soumission
    // Approbation ou rejet : garde le gestionnaire, la date et l'heure (US-24 crit 3).
    bool decider(int idFeuille, const QString& statut, int idGestionnaire, const QString& commentaire);
    // Feuilles soumises qui ont des heures sur un projet du gestionnaire (US-24).
    QList<FeuilleTemps> soumisesPour(int idGestionnaire);

    // Saisies.
    QList<Saisie> saisies(int idFeuille);
    // Ajoute ou remplace les heures d'une tâche pour un jour.
    bool enregistrer(int idFeuille, int idTache, const QDate& date, double heures, const QString& commentaire);
    bool effacer(int idFeuille, int idTache, const QDate& date);

    // Totaux.
    QMap<int, double> heuresParTache();                                // toutes les heures saisies, par tâche
    double heuresEmploye(int idEmploye, const QDate& debut, const QDate& fin);
    QMap<QString, double> heuresParProjet(int idEmploye, const QDate& debut, const QDate& fin);   // code -> heures

    QString derniereErreur() const { return m_erreur; }

private:
    QList<FeuilleTemps> lister(const QString& condition, int idParam);
    QString m_erreur;
};
