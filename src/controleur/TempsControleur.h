#pragma once

#include <QDate>
#include <QList>
#include <QMap>
#include <QString>
#include "../modele/FeuilleTemps.h"
#include "../modele/Tache.h"

enum class ResultatTemps {
    Succes, NonAutorise, FeuilleVerrouillee, TacheFermee, DateFuture, HeuresInvalides,
    CommentaireTropLong, FeuilleVide, ErreurBD
};

// Une ligne de la grille de la semaine : une tâche et ses heures du lundi au dimanche.
struct LigneFeuille {
    Tache tache;
    QMap<QDate, double> heures;
    QMap<QDate, QString> commentaires;
    bool modifiable = false;   // false : tâche terminée, retirée ou feuille verrouillée
};

// Saisie des heures et feuille de la semaine de l'employé connecté (US-17, US-20 à US-23, US-29).
class TempsControleur {
public:
    static constexpr int COMMENTAIRE_MAX = 200;

    // Le lundi de la semaine qui contient ce jour.
    static QDate lundi(const QDate& jour);

    // La feuille de la semaine (id = 0 si rien n'est encore saisi : elle est créée à la 1re saisie).
    FeuilleTemps feuille(const QDate& jour);

    // Brouillon ou Rejetée : l'employé peut modifier. Soumise ou Approuvée : verrouillée (US-23, US-24).
    static bool estModifiable(const FeuilleTemps& feuille);

    // Lignes de la grille : tâches où l'on peut saisir + tâches déjà saisies dans la semaine (US-22).
    QList<LigneFeuille> lignes(const FeuilleTemps& feuille);

    // US-20 et US-21 : mes tâches qui ne sont pas terminées.
    QList<Tache> tachesSaisissables();

    // Ajoute, change ou efface (heures = 0) les heures d'un jour sur une tâche.
    ResultatTemps saisir(const QDate& date, int idTache, double heures, const QString& commentaire = "");

    // Envoie la feuille au gestionnaire (Brouillon ou Rejetée -> Soumise).
    ResultatTemps soumettre(const QDate& jour);

    // Totaux de la grille (US-22 crit 2) et jours ouvrables passés sans heure (US-22 crit 3).
    static QMap<QDate, double> totauxParJour(const QList<LigneFeuille>& lignes);
    static QList<QDate> joursSansHeure(const QDate& lundi, const QList<LigneFeuille>& lignes, const QDate& aujourdhui);

    // US-17 : heures déjà passées sur chaque tâche (toutes les saisies).
    QMap<int, double> heuresPassees();

    // US-29 : mes totaux de la semaine et du mois, et la répartition du mois par projet.
    double totalSemaine(const QDate& jour);
    double totalMois(const QDate& jour);
    QMap<QString, double> repartitionMois(const QDate& jour);

    static QString message(ResultatTemps resultat);

    // Construit les lignes d'une feuille à partir de ses saisies (sert aussi à l'approbation).
    static QList<LigneFeuille> lignesDesSaisies(const FeuilleTemps& feuille);

private:
    static bool estEmploye();
};
