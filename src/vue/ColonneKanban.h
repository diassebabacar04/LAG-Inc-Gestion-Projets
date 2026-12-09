#pragma once

#include <QListWidget>
#include "modele/StatutTache.h"

class CarteKanban;

// Une colonne du Kanban : une liste Qt qui accepte le glisser-déposer des cartes (Babacar).
// Au dépôt, elle n'enregistre rien elle-même : elle émet carteDeposee, et l'écran
// demande au contrôleur de changer le statut puis recharge le tableau.
class ColonneKanban : public QListWidget {
    Q_OBJECT
public:
    explicit ColonneKanban(StatutTache statut, QWidget* parent = nullptr);

    StatutTache statut() const { return m_statut; }
    void ajouterCarte(CarteKanban* carte);

signals:
    void carteDeposee(int idTache, StatutTache vers);

protected:
    void startDrag(Qt::DropActions actions) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void ajusterCartes();
    void surligner(bool actif);
    StatutTache m_statut;
};
