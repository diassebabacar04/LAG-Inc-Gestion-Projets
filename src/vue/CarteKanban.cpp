#include "CarteKanban.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QResizeEvent>
#include <QToolButton>
#include <QVBoxLayout>
#include "StyleGitHub.h"

namespace {

QLabel* avatar(const QString& initiales)
{
    auto* a = new QLabel(initiales);
    a->setFixedSize(22, 22);
    a->setAlignment(Qt::AlignCenter);
    a->setStyleSheet(QString("background: %1; color: white; border-radius: 11px; font-size: 8pt; font-weight: 700;")
                         .arg(couleurAvatar(initiales).name()));
    return a;
}

QString heures(double h)
{
    return QString::number(h, 'g', 4) + " h";
}

}

CarteKanban::CarteKanban(const Tache& tache, const QString& reference, const QString& parent,
                         bool gestion, QWidget* parent_)
    : QFrame(parent_), m_tache(tache)
{
    setObjectName("carte");
    setCursor(Qt::OpenHandCursor);

    // Ligne 1 : rond de statut + référence, bouton ⋯, avatar de l'assigné.
    auto* rond = new QLabel("●");
    rond->setStyleSheet(QString("color: %1; font-size: 9pt;").arg(couleurStatut(tache.statut).name()));
    auto* ref = new QLabel(reference);
    ref->setObjectName("refCarte");

    auto* plus = new QToolButton;
    plus->setObjectName("boutonPlus");
    plus->setText("⋯");
    plus->setToolTip("Actions");
    plus->setCursor(Qt::PointingHandCursor);
    plus->setPopupMode(QToolButton::InstantPopup);

    auto* menu = new QMenu(plus);
    if (gestion) {
        menu->addAction("Ajouter une sous-tâche", this, [this] { emit ajouterSousTache(m_tache.id); });
        menu->addAction("Assigner un employé…", this, [this] { emit assigner(m_tache.id); });
        if (m_tache.idAssigne)
            menu->addAction("Retirer l'assignation", this, [this] { emit retirerAssignation(m_tache.id); });
        menu->addAction("Modifier…", this, [this] { emit modifier(m_tache.id); });
        menu->addAction("Supprimer", this, [this] { emit supprimer(m_tache.id); });
        menu->addSeparator();
    }
    QMenu* deplacerVers = menu->addMenu("Déplacer vers");
    for (StatutTache s : Statut::tous()) {
        if (s == tache.statut) continue;
        deplacerVers->addAction(Statut::texte(s), this, [this, s] { emit deplacer(m_tache.id, s); });
    }
    plus->setMenu(menu);

    auto* ligne1 = new QHBoxLayout;
    ligne1->setSpacing(4);
    ligne1->addWidget(rond);
    ligne1->addWidget(ref);
    ligne1->addStretch();
    ligne1->addWidget(plus);
    if (tache.idAssigne != 0) {
        QLabel* a = avatar(tache.initialesAssigne);
        a->setToolTip("Assignée à " + tache.nomAssigne);
        ligne1->addWidget(a);
    }

    // Ligne 2 : titre.
    auto* titre = new QLabel(tache.titre);
    titre->setObjectName("titreCarte");
    titre->setWordWrap(true);

    // Ligne 3 : pastilles (tâche parente, heures, assigné).
    auto* ligne3 = new QHBoxLayout;
    ligne3->setSpacing(4);
    if (!parent.isEmpty()) {
        m_texteParent = "↳ " + parent;
        m_parent = new QLabel(m_texteParent);
        m_parent->setObjectName("pastilleParent");
        m_parent->setToolTip("Sous-tâche de « " + parent + " »");
        ligne3->addWidget(m_parent);
    }
    m_heures = new QLabel(heures(tache.heuresEstimees));
    m_heures->setObjectName("pastille");
    m_heures->setToolTip("Heures estimées");
    ligne3->addWidget(m_heures);
    ligne3->addStretch();

    auto* colonne = new QVBoxLayout(this);
    colonne->setContentsMargins(10, 7, 8, 9);
    colonne->setSpacing(5);
    colonne->addLayout(ligne1);
    colonne->addWidget(titre);
    colonne->addLayout(ligne3);

    if (tache.idAssigne != 0) {
        setToolTip(tache.titre + "\nAssignée à " + tache.nomAssigne);
    } else {
        setToolTip(tache.titre + "\nNon assignée");
    }
}

// Raccourcit la pastille de la tâche parente avec « … » si la carte est étroite.
void CarteKanban::resizeEvent(QResizeEvent* event)
{
    QFrame::resizeEvent(event);
    if (!m_parent) return;
    const int disponible = event->size().width() - 18 - m_heures->sizeHint().width() - 4 - 36;
    m_parent->setText(m_parent->fontMetrics().elidedText(m_texteParent, Qt::ElideRight, qMax(40, disponible)));
}
