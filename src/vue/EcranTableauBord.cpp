#include "EcranTableauBord.h"

#include <QComboBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QPushButton>
#include "GraphiqueBarres.h"
#include "OutilsVue.h"

EcranTableauBord::EcranTableauBord(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    m_projet = new QComboBox;
    m_projet->setMinimumWidth(220);
    auto* exporter = new QPushButton("Exporter en CSV");
    auto* haut = new QHBoxLayout;
    haut->addWidget(titrePage("Tableau de bord — Estimé vs réel"));
    haut->addStretch();
    haut->addWidget(m_projet);
    haut->addWidget(exporter);

    auto* tuiles = new QHBoxLayout;
    tuiles->addWidget(tuile("Heures estimées", m_estimees));
    tuiles->addWidget(tuile("Heures réelles", m_reelles, "#0969da"));
    tuiles->addWidget(tuile("Projets en dépassement", m_depassements, "#cf222e"));

    m_graphique = new GraphiqueBarres;
    m_graphique->setFixedHeight(220);
    m_table = nouveauTableau({ "Projet / tâche", "Heures estimées", "Heures réelles", "Écart", "% consommé" });
    m_table->verticalHeader()->setDefaultSectionSize(28);

    auto* legende = new QLabel("<span style='color:#cf222e'>En rouge : dépassement de l'estimation</span> · "
                               "<span style='color:#bc4c00'>en orange : plus de 80 % consommés</span>");

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addLayout(haut);
    l->addLayout(tuiles);
    l->addWidget(m_graphique);
    l->addWidget(m_table, 1);
    l->addWidget(legende);

    connect(m_projet, &QComboBox::currentIndexChanged, this, &EcranTableauBord::afficher);
    connect(exporter, &QPushButton::clicked, this, &EcranTableauBord::exporter);
}

void EcranTableauBord::recharger()
{
    m_lignes = SuiviControleur().tableau();
    const QString choix = m_projet->currentData().toString();
    m_projet->blockSignals(true);
    m_projet->clear();
    m_projet->addItem("Tous les projets", "");
    for (const LigneSuivi& l : m_lignes) {
        if (l.estProjet) m_projet->addItem(l.codeProjet + " — " + l.nom, l.codeProjet);
    }
    m_projet->setCurrentIndex(qMax(0, m_projet->findData(choix)));
    m_projet->blockSignals(false);
    afficher();
}

void EcranTableauBord::afficher()
{
    const QString code = m_projet->currentData().toString();
    double estimees = 0, reelles = 0;
    int depassements = 0;
    QList<Barre> barres;
    QList<LigneSuivi> visibles;
    for (const LigneSuivi& l : m_lignes) {
        if (!code.isEmpty() && l.codeProjet != code) continue;
        visibles.append(l);
        if (!l.estProjet) continue;
        estimees += l.estimees;
        reelles += l.reelles;
        if (l.alerte == LigneSuivi::Alerte::Rouge) ++depassements;
        Barre b;
        b.etiquette = l.codeProjet;
        b.valeur1 = l.estimees;
        b.valeur2 = l.reelles;
        if (l.alerte == LigneSuivi::Alerte::Rouge) b.couleur2 = QColor("#cf222e");
        barres.append(b);
    }
    m_estimees->setText(texteHeures(estimees));
    m_reelles->setText(texteHeures(reelles));
    m_depassements->setText(QString::number(depassements));
    m_graphique->definir("Heures estimées vs réelles par projet", barres, "Estimées", "Réelles");

    m_table->setRowCount(visibles.size());
    for (int i = 0; i < visibles.size(); ++i) {
        const LigneSuivi& l = visibles.at(i);
        const QColor couleur = l.alerte == LigneSuivi::Alerte::Rouge  ? QColor("#cf222e")
                             : l.alerte == LigneSuivi::Alerte::Orange ? QColor("#bc4c00") : QColor("#1f2328");
        const QStringList textes = {
            l.estProjet ? l.codeProjet + " — " + l.nom : QString(l.niveau * 4, ' ') + l.nom,
            texteHeures(l.estimees), texteHeures(l.reelles),
            (l.ecart() > 0 ? "+" : "") + texteHeures(l.ecart()),
            QString::number(l.pourcentage()) + " %"
        };
        for (int c = 0; c < textes.size(); ++c) {
            auto* item = new QTableWidgetItem(textes.at(c));
            item->setForeground(couleur);
            if (l.estProjet) {
                QFont f = item->font();
                f.setBold(true);
                item->setFont(f);
                item->setBackground(QColor("#eef6ff"));
            }
            m_table->setItem(i, c, item);
        }
    }
    m_table->resizeColumnsToContents();
    m_table->setColumnWidth(0, qMax(m_table->columnWidth(0), 320));
    m_table->horizontalHeader()->setStretchLastSection(true);
}

void EcranTableauBord::exporter()
{
    const QString code = m_projet->currentData().toString();
    const QString chemin = QFileDialog::getSaveFileName(this, "Exporter le tableau de bord",
        "tableau_de_bord" + (code.isEmpty() ? QString() : "_" + code) + ".csv", "Fichier CSV (*.csv)");
    if (chemin.isEmpty()) return;
    if (SuiviControleur().exporterCsv(chemin, code))
        QMessageBox::information(this, "Export", "Le fichier a été enregistré :\n" + chemin);
    else
        QMessageBox::warning(this, "Export", "Impossible d'écrire le fichier.");
}
