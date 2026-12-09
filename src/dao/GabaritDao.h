#pragma once

#include <QList>
#include <QString>
#include "../modele/Gabarit.h"

// Seul endroit qui lit et écrit modele_projet et modele_tache. Requêtes préparées seulement.
class GabaritDao {
public:
    QList<Gabarit> lister();
    QList<TacheGabarit> taches(int idModele);     // triées par id : le parent avant l'enfant
    bool nomExiste(const QString& nom);
    // Crée le gabarit et ses tâches (les idParent des tâches reçues sont leurs id d'origine).
    int creer(const QString& nom, const QString& description, const QList<TacheGabarit>& taches);
    bool supprimer(int idModele);

    QString derniereErreur() const { return m_erreur; }

private:
    QString m_erreur;
};
