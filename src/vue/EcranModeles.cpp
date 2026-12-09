#include "EcranModeles.h"

#include <QHBoxLayout>
#include <QInputDialog>
#include <QLineEdit>
#include <QMap>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QTreeWidget>
#include "Dialogues.h"
#include "OutilsVue.h"
#include "controleur/GabaritControleur.h"

EcranModeles::EcranModeles(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    m_recherche = new QLineEdit;
    m_recherche->setPlaceholderText("Rechercher un modèle…");
    m_recherche->setClearButtonEnabled(true);
    m_recherche->setMaximumWidth(360);

    m_table = nouveauTableau({ "Nom du modèle", "Tâches", "Description", "Actions" });
    m_table->verticalHeader()->setDefaultSectionSize(40);

    m_apercu = new QTreeWidget;
    m_apercu->setHeaderLabels({ "Tâche", "H. est." });

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addWidget(titrePage("Modèles de projets"));
    l->addWidget(m_recherche);
    l->addWidget(m_table, 1);
    l->addWidget(titreSection("Aperçu de l'arborescence"));
    l->addWidget(m_apercu, 1);
    l->addWidget(sousTitre("Pour créer un modèle : ouvrez un de vos projets puis « Enregistrer comme gabarit ». "
                           "Supprimer un modèle ne touche pas les projets déjà créés avec lui."));

    connect(m_recherche, &QLineEdit::textChanged, this, &EcranModeles::filtrer);
    connect(m_table, &QTableWidget::currentCellChanged, this, [this](int ligne) {
        if (ligne >= 0 && m_table->item(ligne, 0)) apercu(m_table->item(ligne, 0)->data(Qt::UserRole).toInt());
    });
}

void EcranModeles::recharger()
{
    m_gabarits = GabaritControleur().lister();
    filtrer();
}

void EcranModeles::filtrer()
{
    const QString texte = m_recherche->text().trimmed();
    QList<Gabarit> visibles;
    for (const Gabarit& g : m_gabarits) if (g.nom.contains(texte, Qt::CaseInsensitive)) visibles.append(g);

    m_table->setRowCount(visibles.size());
    for (int i = 0; i < visibles.size(); ++i) {
        const Gabarit g = visibles.at(i);
        auto* nom = new QTableWidgetItem(g.nom);
        nom->setData(Qt::UserRole, g.id);
        m_table->setItem(i, 0, nom);
        m_table->setItem(i, 1, new QTableWidgetItem(QString::number(g.nbTaches)));
        m_table->setItem(i, 2, new QTableWidgetItem(g.description));

        auto* creer = new QPushButton("Créer un projet");
        creer->setObjectName("primaire");
        auto* supprimer = new QPushButton("Supprimer");
        supprimer->setObjectName("danger");
        auto* actions = new QWidget;
        auto* a = new QHBoxLayout(actions);
        a->setContentsMargins(4, 2, 4, 2);
        a->addWidget(creer);
        a->addWidget(supprimer);
        a->addStretch();
        m_table->setCellWidget(i, 3, actions);
        connect(creer, &QPushButton::clicked, this, [this, g] { creerProjet(g); });
        connect(supprimer, &QPushButton::clicked, this, [this, g] { this->supprimer(g); });
    }
    m_table->resizeColumnsToContents();
    m_table->setColumnWidth(0, qMax(m_table->columnWidth(0), 200));
    m_table->horizontalHeader()->setStretchLastSection(true);
    if (!visibles.isEmpty()) m_table->setCurrentCell(0, 0);
    else m_apercu->clear();
}

void EcranModeles::apercu(int idModele)
{
    // L'arborescence est affichée avant la création du projet (US-18 crit 1).
    m_apercu->clear();
    QMap<int, QTreeWidgetItem*> items;
    for (const TacheGabarit& t : GabaritControleur().apercu(idModele)) {
        QTreeWidgetItem* parent = items.value(t.idParent, nullptr);
        auto* item = parent ? new QTreeWidgetItem(parent) : new QTreeWidgetItem(m_apercu);
        item->setText(0, t.titre);
        item->setText(1, texteHeures(t.heuresEstimees));
        items.insert(t.id, item);
    }
    m_apercu->expandAll();
    m_apercu->resizeColumnToContents(0);
}

void EcranModeles::creerProjet(const Gabarit& g)
{
    // Le nouveau projet reçoit son propre code, nom et dates ; le gabarit reste inchangé (US-18).
    DialogProjet d(this, g.id, g.nom);
    if (d.exec() == QDialog::Accepted) emit projetChoisi(d.idProjetCree());
}

void EcranModeles::supprimer(const Gabarit& g)
{
    // Double confirmation (US-19) : d'abord Oui, puis le nom exact du modèle.
    if (QMessageBox::warning(this, "Supprimer le modèle ?",
            "Voulez-vous vraiment supprimer « " + g.nom + " » ?\nCette action est irréversible.",
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) return;
    bool ok = false;
    const QString nom = QInputDialog::getText(this, "Supprimer le modèle ?",
        "Tapez le nom exact du modèle pour confirmer :\n" + g.nom, QLineEdit::Normal, "", &ok);
    if (!ok) return;
    const ResultatGabarit r = GabaritControleur().supprimer(g.id, nom);
    if (r == ResultatGabarit::Succes)
        QMessageBox::information(this, "Modèles", "Le modèle « " + g.nom + " » est supprimé.");
    else
        QMessageBox::warning(this, "Modèles", GabaritControleur::message(r));
    QTimer::singleShot(0, this, &EcranModeles::recharger);
}
