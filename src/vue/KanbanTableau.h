#pragma once

#include <QLabel>
#include <QList>
#include <QMap>
#include <QWidget>
#include "modele/Projet.h"
#include "modele/Tache.h"

class ColonneKanban;

// Le tableau Kanban : 5 colonnes comme GitHub Projects (Babacar).
class KanbanTableau : public QWidget {
    Q_OBJECT
public:
    explicit KanbanTableau(QWidget* parent = nullptr);

    // gestion : true si l'utilisateur est le gestionnaire responsable du projet.
    void afficher(const Projet& projet, const QList<Tache>& taches,
                  const QMap<int, QString>& numeros, bool gestion);

signals:
    void carteDeposee(int idTache, StatutTache vers);
    void ajouterSousTache(int idTache);
    void assigner(int idTache);
    void modifier(int idTache);              // sprint 5
    void retirerAssignation(int idTache);    // sprint 5
    void supprimer(int idTache);             // sprint 5

private:
    QMap<StatutTache, ColonneKanban*> m_colonnes;
    QMap<StatutTache, QLabel*> m_compteurs;
};
