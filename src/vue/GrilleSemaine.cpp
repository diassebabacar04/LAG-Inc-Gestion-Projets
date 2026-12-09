#include "GrilleSemaine.h"

#include <QHeaderView>
#include <QLocale>

namespace {

QTableWidgetItem* cellule(const QString& texte, Qt::Alignment alignement = Qt::AlignCenter)
{
    auto* c = new QTableWidgetItem(texte);
    c->setTextAlignment(alignement | Qt::AlignVCenter);
    return c;
}

QString nombre(double h)
{
    return QString::number(h, 'g', 6);
}

}

GrilleSemaine::GrilleSemaine(QWidget* parent) : QTableWidget(parent)
{
    setColumnCount(9);
    horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    for (int c = 1; c < 9; ++c) setColumnWidth(c, c == 8 ? 80 : 70);
    verticalHeader()->hide();
    verticalHeader()->setDefaultSectionSize(34);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setShowGrid(true);
}

int GrilleSemaine::idTache(int ligne) const
{
    const QTableWidgetItem* c = item(ligne, 0);
    return c ? c->data(Qt::UserRole).toInt() : 0;
}

QDate GrilleSemaine::jour(int colonne) const
{
    if (colonne < 1 || colonne > 7) return QDate();
    return m_lundi.addDays(colonne - 1);
}

void GrilleSemaine::afficher(const QDate& lundi, const QList<LigneFeuille>& lignes, bool feuilleOuverte,
                             const QDate& aujourdhui)
{
    m_lundi = lundi;
    QFont gras = font();
    gras.setBold(true);
    const QLocale fr(QLocale::French);
    QStringList entetes = { "Tâche" };
    for (int i = 0; i < 7; ++i) {
        const QDate d = lundi.addDays(i);
        entetes << fr.dayName(d.dayOfWeek(), QLocale::ShortFormat).left(3) + " " + QString::number(d.day());
    }
    entetes << "Total";
    setHorizontalHeaderLabels(entetes);

    clearContents();
    setRowCount(lignes.size() + 1);
    for (int r = 0; r < lignes.size(); ++r) {
        const LigneFeuille& l = lignes.at(r);
        const bool fermee = feuilleOuverte && !l.modifiable;   // tâche terminée ou retirée (US-21, US-16)
        auto* nom = cellule(l.tache.codeProjet + " · " + l.tache.titre + (fermee ? "   (fermée)" : ""),
                            Qt::AlignLeft);
        nom->setData(Qt::UserRole, l.modifiable ? l.tache.id : 0);
        if (fermee) nom->setForeground(QColor("#8c959f"));
        setItem(r, 0, nom);

        double total = 0;
        for (int i = 0; i < 7; ++i) {
            const QDate d = lundi.addDays(i);
            const double h = l.heures.value(d);
            total += h;
            auto* c = cellule(h > 0 ? nombre(h) : (fermee ? "—" : ""));
            if (!l.commentaires.value(d).isEmpty()) c->setToolTip(l.commentaires.value(d));
            if (fermee) c->setForeground(QColor("#8c959f"));
            if (d > aujourdhui) c->setBackground(QColor("#f6f8fa"));   // jour futur
            setItem(r, i + 1, c);
        }
        auto* t = cellule(nombre(total) + " h");
        t->setFont(gras);
        setItem(r, 8, t);
    }

    // Dernière ligne : totaux par jour, jours ouvrables sans heure en orange (US-22 crit 3).
    const int r = lignes.size();
    const QMap<QDate, double> totaux = TempsControleur::totauxParJour(lignes);
    const QList<QDate> vides = TempsControleur::joursSansHeure(lundi, lignes, aujourdhui);
    auto* libelle = cellule("Total de la semaine", Qt::AlignLeft);
    libelle->setFont(gras);
    setItem(r, 0, libelle);
    double semaine = 0;
    for (int i = 0; i < 7; ++i) {
        const QDate d = lundi.addDays(i);
        semaine += totaux.value(d);
        auto* c = cellule(nombre(totaux.value(d)));
        c->setFont(gras);
        if (vides.contains(d)) {
            c->setBackground(QColor("#fff1e5"));
            c->setForeground(QColor("#bc4c00"));
            c->setToolTip("Aucune heure saisie ce jour-là.");
        }
        setItem(r, i + 1, c);
    }
    auto* t = cellule(nombre(semaine) + " h");
    t->setFont(gras);
    setItem(r, 8, t);
}
