#pragma once
// Petits morceaux d'interface réutilisés par les écrans du sprint 5 (Babacar).

#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>

inline QString texteHeures(double h)
{
    return QString::number(h, 'g', 6) + " h";
}

inline QLabel* titrePage(const QString& texte)
{
    auto* t = new QLabel(texte);
    t->setObjectName("titrePage");
    return t;
}

inline QLabel* sousTitre(const QString& texte = "")
{
    auto* t = new QLabel(texte);
    t->setObjectName("sousTitre");
    t->setWordWrap(true);
    return t;
}

inline QLabel* titreSection(const QString& texte)
{
    auto* t = new QLabel(texte);
    t->setStyleSheet("font-size: 12pt; font-weight: 600;");
    return t;
}

// Bandeau d'information (bleu) ou d'alerte (rouge), comme sur GitHub.
inline QLabel* bandeau(const QString& texte, bool alerte = false)
{
    auto* b = new QLabel(texte);
    b->setWordWrap(true);
    b->setStyleSheet(alerte
        ? "background: #ffebe9; border: 1px solid #ff8182; border-radius: 6px; padding: 8px 12px; color: #82071e;"
        : "background: #ddf4ff; border: 1px solid #54aeff; border-radius: 6px; padding: 8px 12px;");
    return b;
}

inline QTableWidget* nouveauTableau(const QStringList& colonnes)
{
    auto* t = new QTableWidget(0, colonnes.size());
    t->setHorizontalHeaderLabels(colonnes);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    t->horizontalHeader()->setStretchLastSection(true);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(34);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setShowGrid(false);
    t->setAlternatingRowColors(true);
    return t;
}

// Tuile du tableau de bord : un petit titre gris et un grand nombre (mockup figure 7).
inline QFrame* tuile(const QString& titre, QLabel*& valeur, const QString& couleur = "#1f2328")
{
    auto* f = new QFrame;
    f->setObjectName("enteteProjet");
    auto* t = new QLabel(titre);
    t->setObjectName("sousTitre");
    t->setAlignment(Qt::AlignCenter);
    valeur = new QLabel("0 h");
    valeur->setAlignment(Qt::AlignCenter);
    valeur->setStyleSheet("font-size: 20pt; font-weight: 700; color: " + couleur + ";");
    auto* l = new QVBoxLayout(f);
    l->setContentsMargins(12, 8, 12, 8);
    l->addWidget(t);
    l->addWidget(valeur);
    return f;
}
