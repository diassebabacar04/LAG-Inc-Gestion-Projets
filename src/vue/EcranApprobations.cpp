#include "EcranApprobations.h"

#include <optional>
#include <QDialog>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include "GrilleSemaine.h"
#include "OutilsVue.h"
#include "controleur/ApprobationControleur.h"

EcranApprobations::EcranApprobations(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    m_aucune = sousTitre("Aucune feuille de temps à réviser pour vos projets.");
    m_table = nouveauTableau({ "Employé", "Semaine", "Total", "Statut", "Actions" });
    m_table->verticalHeader()->setDefaultSectionSize(40);
    m_table->setSelectionMode(QAbstractItemView::NoSelection);

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addWidget(titrePage("Approbation des feuilles de temps"));
    l->addWidget(sousTitre("Feuilles soumises qui contiennent des heures sur vos projets."));
    l->addWidget(m_aucune);
    l->addWidget(m_table, 1);
    l->addWidget(bandeau("ℹ Une feuille approuvée est verrouillée : l'employé ne peut plus la modifier. "
                         "Une feuille refusée redevient modifiable par l'employé."));
}

void EcranApprobations::recharger()
{
    const QList<FeuilleTemps> feuilles = ApprobationControleur().aReviser();
    m_aucune->setVisible(feuilles.isEmpty());
    m_table->setRowCount(feuilles.size());
    for (int i = 0; i < feuilles.size(); ++i) {
        const FeuilleTemps& f = feuilles.at(i);
        m_table->setItem(i, 0, new QTableWidgetItem(f.nomEmploye));
        m_table->setItem(i, 1, new QTableWidgetItem(QString("%1  (%2 au %3)").arg(f.debutSemaine.weekNumber())
                                 .arg(f.debutSemaine.toString("yyyy-MM-dd"), f.finSemaine().toString("yyyy-MM-dd"))));
        m_table->setItem(i, 2, new QTableWidgetItem(texteHeures(f.total)));   // total par employé (US-24 crit 1)
        auto* statut = new QTableWidgetItem(f.statutAffiche());
        statut->setForeground(QColor("#9a6700"));
        m_table->setItem(i, 3, statut);

        auto* boutonVoir = new QPushButton("Voir le détail");
        auto* boutonApprouver = new QPushButton("Approuver");
        boutonApprouver->setObjectName("primaire");
        auto* boutonRefuser = new QPushButton("Refuser");
        boutonRefuser->setObjectName("danger");
        auto* actions = new QWidget;
        auto* a = new QHBoxLayout(actions);
        a->setContentsMargins(4, 2, 4, 2);
        a->addWidget(boutonVoir);
        a->addWidget(boutonApprouver);
        a->addWidget(boutonRefuser);
        a->addStretch();
        m_table->setCellWidget(i, 4, actions);

        const int id = f.id;
        connect(boutonVoir, &QPushButton::clicked, this, [this, id] { this->voir(id); });
        connect(boutonApprouver, &QPushButton::clicked, this, [this, id] { this->approuver(id); });
        connect(boutonRefuser, &QPushButton::clicked, this, [this, id] { this->refuser(id); });
    }
    m_table->resizeColumnsToContents();
    m_table->horizontalHeader()->setStretchLastSection(true);
}

void EcranApprobations::voir(int idFeuille)
{
    // Détail par tâche et par jour avant d'approuver (US-24 crit 2).
    std::optional<FeuilleTemps> f;
    for (const FeuilleTemps& x : ApprobationControleur().aReviser()) if (x.id == idFeuille) f = x;
    if (!f) return;
    QDialog d(this);
    d.setWindowTitle("LAG Inc. — Feuille de " + f->nomEmploye);
    d.resize(900, 360);
    auto* grille = new GrilleSemaine;
    grille->afficher(f->debutSemaine, ApprobationControleur().detail(idFeuille), false);
    auto* b = new QDialogButtonBox(QDialogButtonBox::Close);
    b->button(QDialogButtonBox::Close)->setText("Fermer");
    connect(b, &QDialogButtonBox::rejected, &d, &QDialog::reject);
    auto* l = new QVBoxLayout(&d);
    l->addWidget(titreSection(f->nomEmploye + " — semaine du " + f->debutSemaine.toString("yyyy-MM-dd")));
    l->addWidget(grille, 1);
    l->addWidget(b);
    d.exec();
}

void EcranApprobations::approuver(int idFeuille)
{
    const ResultatApprobation r = ApprobationControleur().approuver(idFeuille);
    if (r == ResultatApprobation::Succes)
        QMessageBox::information(this, "Approbation", "Feuille approuvée et verrouillée.");
    else
        QMessageBox::warning(this, "Approbation", ApprobationControleur::message(r));
    QTimer::singleShot(0, this, &EcranApprobations::recharger);   // après la fin du clic
}

void EcranApprobations::refuser(int idFeuille)
{
    bool ok = false;
    const QString commentaire = QInputDialog::getMultiLineText(this, "Refuser la feuille",
        "Commentaire pour l'employé (obligatoire) :", "", &ok);
    if (!ok) return;
    const ResultatApprobation r = ApprobationControleur().rejeter(idFeuille, commentaire);
    if (r == ResultatApprobation::Succes)
        QMessageBox::information(this, "Approbation", "Feuille renvoyée à l'employé avec votre commentaire.");
    else
        QMessageBox::warning(this, "Approbation", ApprobationControleur::message(r));
    QTimer::singleShot(0, this, &EcranApprobations::recharger);
}
