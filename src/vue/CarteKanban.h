#pragma once

#include <QFrame>
#include "modele/Tache.h"

// Une carte du Kanban, dessinée comme une carte GitHub Projects (Babacar).
class CarteKanban : public QFrame {
    Q_OBJECT
public:
    // reference : "PRJ-001 · 2.1" ; parent : titre de la tâche parente (vide si 1er niveau) ;
    // gestion : true si l'utilisateur est le gestionnaire responsable (menu complet).
    CarteKanban(const Tache& tache, const QString& reference, const QString& parent,
                bool gestion, QWidget* parent_ = nullptr);

    int idTache() const { return m_tache.id; }

signals:
    void ajouterSousTache(int idTache);
    void assigner(int idTache);
    void modifier(int idTache);              // sprint 5 (US-14)
    void retirerAssignation(int idTache);    // sprint 5 (US-16)
    void supprimer(int idTache);             // sprint 5 (US-14)
    void deplacer(int idTache, StatutTache vers);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    Tache m_tache;
    QString m_texteParent;
    class QLabel* m_parent = nullptr;
    class QLabel* m_heures = nullptr;
};
