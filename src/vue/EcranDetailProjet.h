#pragma once

#include <QList>
#include <QWidget>
#include "modele/Projet.h"
#include "modele/Tache.h"

class KanbanTableau;
class QComboBox;
class QLabel;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QTreeWidget;

// Détail d'un projet (mockups figures 3 et 4) : en-tête, vue Liste en arbre et vue Kanban.
class EcranDetailProjet : public QWidget {
    Q_OBJECT
public:
    explicit EcranDetailProjet(QWidget* parent = nullptr);
    bool charger(int idProjet);   // false si le projet n'est pas visible

signals:
    void retour();
    void projetSupprime();

private:
    void recharger();
    void remplirListe(const QMap<int, QString>& numeros);
    void ajouterTache(int idParent);
    void assignerTache(int idTache);
    void deplacerTache(int idTache, StatutTache vers);
    void menuListe(const QPoint& position);
    // Sprint 5.
    void modifierTache(int idTache);
    void retirerAssignation(int idTache);
    void supprimerTache(int idTache);
    void changerStatutProjet();
    void supprimerProjet();
    void enregistrerGabarit();
    Tache tache(int idTache) const;

    Projet m_projet;
    QList<Tache> m_taches;
    bool m_gestion = false;

    QLabel *m_titre, *m_gestionnaire, *m_statut, *m_debut, *m_fin, *m_budget, *m_estime;
    QPushButton *m_ajouter, *m_boutonListe, *m_boutonKanban, *m_gabarit, *m_supprimer;
    QComboBox* m_choixStatut;
    QProgressBar* m_avancement;
    QStackedWidget* m_vues;
    QTreeWidget* m_liste;
    KanbanTableau* m_kanban;
};
