#pragma once

#include <QList>
#include <QStringList>
#include <QWidget>
#include "controleur/Routeur.h"

class QHBoxLayout;

// Un écran des mockups du sprint 1, rempli avec des données fictives (sprint 3).
// Les vraies données arrivent aux sprints suivants.
class EcranMaquette : public QWidget {
    Q_OBJECT
public:
    EcranMaquette(const QString& titre, const QString& sousTitre, const QStringList& colonnes,
                  const QList<QStringList>& lignes, QWidget* parent = nullptr);

    // Bouton en haut à droite qui ouvre un autre écran (ex. « Vue Kanban »).
    void ajouterBouton(const QString& texte, Ecran cible);

signals:
    void aller(Ecran ecran);

private:
    QHBoxLayout* m_boutons;
};

// Fabrique l'écran fictif d'un mockup (tous sauf Connexion).
EcranMaquette* creerEcran(Ecran ecran);
