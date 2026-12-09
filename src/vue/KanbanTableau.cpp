#include "KanbanTableau.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include "CarteKanban.h"
#include "ColonneKanban.h"
#include "StyleGitHub.h"

KanbanTableau::KanbanTableau(QWidget* parent) : QWidget(parent)
{
    auto* rangee = new QHBoxLayout(this);
    rangee->setContentsMargins(0, 0, 0, 0);
    rangee->setSpacing(10);

    for (StatutTache s : Statut::tous()) {
        auto* cadre = new QFrame;
        cadre->setObjectName("colonneKanban");
        cadre->setMinimumWidth(190);

        // En-tête : rond de couleur, nom, nombre de cartes ; puis la description.
        auto* rond = new QLabel;
        rond->setFixedSize(14, 14);
        rond->setStyleSheet(QString("border: 2px solid %1; border-radius: 7px; background: transparent;")
                                .arg(couleurStatut(s).name()));
        auto* nom = new QLabel(Statut::texte(s));
        nom->setObjectName("nomColonne");
        auto* compteur = new QLabel("0");
        compteur->setObjectName("compteurColonne");

        auto* entete = new QHBoxLayout;
        entete->setSpacing(7);
        entete->addWidget(rond);
        entete->addWidget(nom);
        entete->addWidget(compteur);
        entete->addStretch();

        auto* description = new QLabel(descriptionStatut(s));
        description->setObjectName("descriptionColonne");

        auto* liste = new ColonneKanban(s);
        connect(liste, &ColonneKanban::carteDeposee, this, &KanbanTableau::carteDeposee, Qt::QueuedConnection);

        auto* colonne = new QVBoxLayout(cadre);
        colonne->setContentsMargins(8, 10, 8, 8);
        colonne->setSpacing(4);
        colonne->addLayout(entete);
        colonne->addWidget(description);
        colonne->addSpacing(4);
        colonne->addWidget(liste, 1);

        rangee->addWidget(cadre, 1);
        m_colonnes.insert(s, liste);
        m_compteurs.insert(s, compteur);
    }
}

void KanbanTableau::afficher(const Projet& projet, const QList<Tache>& taches,
                             const QMap<int, QString>& numeros, bool gestion)
{
    QMap<int, QString> titres;
    for (const Tache& t : taches) titres.insert(t.id, t.titre);

    for (ColonneKanban* c : m_colonnes) c->clear();

    for (const Tache& t : taches) {
        const QString reference = projet.code + " · " + numeros.value(t.id);
        auto* carte = new CarteKanban(t, reference, titres.value(t.idParent), gestion);
        connect(carte, &CarteKanban::ajouterSousTache, this, &KanbanTableau::ajouterSousTache, Qt::QueuedConnection);
        connect(carte, &CarteKanban::assigner, this, &KanbanTableau::assigner, Qt::QueuedConnection);
        connect(carte, &CarteKanban::modifier, this, &KanbanTableau::modifier, Qt::QueuedConnection);
        connect(carte, &CarteKanban::retirerAssignation, this, &KanbanTableau::retirerAssignation, Qt::QueuedConnection);
        connect(carte, &CarteKanban::supprimer, this, &KanbanTableau::supprimer, Qt::QueuedConnection);
        connect(carte, &CarteKanban::deplacer, this, &KanbanTableau::carteDeposee, Qt::QueuedConnection);
        m_colonnes.value(t.statut)->ajouterCarte(carte);
    }

    for (StatutTache s : Statut::tous()) {
        m_compteurs.value(s)->setText(QString::number(m_colonnes.value(s)->count()));
    }
}
