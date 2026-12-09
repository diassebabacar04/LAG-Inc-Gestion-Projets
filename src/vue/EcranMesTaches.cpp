#include "EcranMesTaches.h"

#include <QHBoxLayout>
#include <QLocale>
#include "GraphiqueBarres.h"
#include "OutilsVue.h"
#include "StyleGitHub.h"
#include "controleur/TacheControleur.h"
#include "controleur/TempsControleur.h"

namespace {

QStringList COLONNES = { "Projet", "Tâche", "Statut", "Estimé", "Passé", "Restant" };

void remplir(QTableWidget* table, const QList<Tache>& taches, const QMap<int, double>& passees)
{
    table->setRowCount(taches.size());
    for (int i = 0; i < taches.size(); ++i) {
        const Tache& t = taches.at(i);
        const double passe = passees.value(t.id);
        const double restant = t.heuresEstimees - passe;   // peut être négatif (US-17 crit 2)
        auto* code = new QTableWidgetItem(t.codeProjet);
        code->setData(Qt::UserRole, t.idProjet);
        table->setItem(i, 0, code);
        table->setItem(i, 1, new QTableWidgetItem(t.titre));
        auto* statut = new QTableWidgetItem("●  " + Statut::texte(t.statut));
        statut->setForeground(couleurStatut(t.statut));
        table->setItem(i, 2, statut);
        table->setItem(i, 3, new QTableWidgetItem(texteHeures(t.heuresEstimees)));
        table->setItem(i, 4, new QTableWidgetItem(texteHeures(passe)));
        auto* reste = new QTableWidgetItem(texteHeures(restant));
        if (restant < 0) reste->setForeground(QColor("#cf222e"));
        table->setItem(i, 5, reste);
    }
    table->resizeColumnsToContents();
    table->setColumnWidth(1, qMax(table->columnWidth(1), 240));
    table->horizontalHeader()->setStretchLastSection(true);
}

}

EcranMesTaches::EcranMesTaches(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    auto* tuiles = new QHBoxLayout;
    tuiles->addWidget(tuile("Mes heures cette semaine", m_semaine, "#0969da"));
    tuiles->addWidget(tuile("Mes heures ce mois-ci", m_mois, "#1a7f37"));
    m_graphique = new GraphiqueBarres;
    m_graphique->setFixedHeight(200);

    m_enCours = nouveauTableau(COLONNES);
    m_terminees = nouveauTableau(COLONNES);
    m_terminees->setMaximumHeight(150);
    m_titreTerminees = titreSection("Tâches terminées");

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addWidget(titrePage("Mes tâches"));
    l->addLayout(tuiles);
    l->addWidget(m_graphique);
    l->addWidget(titreSection("Tâches en cours"));
    l->addWidget(m_enCours, 1);
    l->addWidget(m_titreTerminees);
    l->addWidget(m_terminees);
    l->addWidget(sousTitre("Seules les tâches qui vous sont assignées apparaissent. Double-cliquez pour ouvrir le projet."));

    for (QTableWidget* t : { m_enCours, m_terminees }) {
        connect(t, &QTableWidget::cellDoubleClicked, this, [this, t](int ligne, int) {
            emit projetChoisi(t->item(ligne, 0)->data(Qt::UserRole).toInt());
        });
    }
}

void EcranMesTaches::recharger()
{
    TempsControleur temps;
    const QDate aujourdhui = QDate::currentDate();
    m_semaine->setText(texteHeures(temps.totalSemaine(aujourdhui)));
    m_mois->setText(texteHeures(temps.totalMois(aujourdhui)));

    QList<Barre> barres;
    const QMap<QString, double> repartition = temps.repartitionMois(aujourdhui);
    for (auto it = repartition.cbegin(); it != repartition.cend(); ++it) {
        Barre b;
        b.etiquette = it.key();
        b.valeur2 = it.value();
        barres.append(b);
    }
    const QLocale fr(QLocale::French);
    m_graphique->definir("Mes heures de " + fr.toString(aujourdhui, "MMMM yyyy") + " par projet", barres);

    // Tâches fermées regroupées à part (US-17 crit 3).
    QList<Tache> enCours, terminees;
    for (const Tache& t : TacheControleur().mesTaches()) {
        (t.statut == StatutTache::Terminee ? terminees : enCours).append(t);
    }
    const QMap<int, double> passees = temps.heuresPassees();
    remplir(m_enCours, enCours, passees);
    remplir(m_terminees, terminees, passees);
    m_titreTerminees->setText(QString("Tâches terminées (%1)").arg(terminees.size()));
}
