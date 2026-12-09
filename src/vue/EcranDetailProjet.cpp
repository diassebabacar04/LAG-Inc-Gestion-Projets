#include "EcranDetailProjet.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QInputDialog>
#include <QProgressBar>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QTreeWidget>
#include <QVBoxLayout>
#include "Dialogues.h"
#include "KanbanTableau.h"
#include "StyleGitHub.h"
#include "controleur/GabaritControleur.h"
#include "controleur/ProjetControleur.h"
#include "controleur/TacheControleur.h"

namespace {

QLabel* info()
{
    auto* l = new QLabel;
    l->setTextFormat(Qt::RichText);
    return l;
}

QString ligne(const QString& nom, const QString& valeur)
{
    return QString("<span style='color:#59636e'>%1 :</span> <b>%2</b>").arg(nom, valeur.toHtmlEscaped());
}

QString heures(double h)
{
    return QString::number(h, 'g', 6) + " h";
}

}

EcranDetailProjet::EcranDetailProjet(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    auto* boutonRetour = new QPushButton("← Projets");
    boutonRetour->setObjectName("lien");
    m_titre = new QLabel;
    m_titre->setObjectName("titrePage");

    // En-tête du projet (comme le mockup).
    m_gestionnaire = info(); m_statut = info(); m_debut = info();
    m_fin = info(); m_budget = info(); m_estime = info();
    auto* entete = new QFrame;
    entete->setObjectName("enteteProjet");
    auto* g = new QGridLayout(entete);
    g->setContentsMargins(14, 10, 14, 10);
    g->setHorizontalSpacing(40);
    g->addWidget(m_gestionnaire, 0, 0);
    g->addWidget(m_debut, 1, 0);        g->addWidget(m_fin, 1, 1);
    g->addWidget(m_budget, 2, 0);       g->addWidget(m_estime, 2, 1);

    // Sprint 5 : statut modifiable (US-09) et avancement (US-27 crit 2).
    m_choixStatut = new QComboBox;
    m_choixStatut->addItem("Actif", "Actif");
    m_choixStatut->addItem("En attente", "EnAttente");
    m_choixStatut->addItem("Complété", "Complete");
    m_avancement = new QProgressBar;
    m_avancement->setRange(0, 100);
    m_avancement->setFormat("%p % des tâches terminées");
    m_avancement->setFixedWidth(260);
    auto* statutLigne = new QHBoxLayout;
    statutLigne->addWidget(m_statut);
    statutLigne->addWidget(m_choixStatut);
    statutLigne->addStretch();
    g->addLayout(statutLigne, 0, 1);
    g->addWidget(m_avancement, 0, 2, 3, 1, Qt::AlignVCenter);

    // Barre d'actions : + Ajouter une tâche, puis Liste / Kanban.
    m_ajouter = new QPushButton("+ Ajouter une tâche");
    m_ajouter->setObjectName("primaire");
    m_boutonListe = new QPushButton("Liste");
    m_boutonKanban = new QPushButton("Kanban");
    for (QPushButton* b : { m_boutonListe, m_boutonKanban }) {
        b->setObjectName("bascule");
        b->setCheckable(true);
    }
    auto* groupe = new QButtonGroup(this);
    groupe->addButton(m_boutonListe);
    groupe->addButton(m_boutonKanban);
    m_boutonKanban->setChecked(true);

    m_gabarit = new QPushButton("Enregistrer comme gabarit");
    m_supprimer = new QPushButton("Supprimer le projet");
    m_supprimer->setObjectName("danger");

    auto* barre = new QHBoxLayout;
    barre->addWidget(m_ajouter);
    barre->addWidget(m_gabarit);
    barre->addWidget(m_supprimer);
    barre->addStretch();
    barre->addWidget(m_boutonListe);
    barre->addWidget(m_boutonKanban);

    // Vue Liste : l'arbre des tâches.
    m_liste = new QTreeWidget;
    m_liste->setHeaderLabels({ "N°", "Tâche", "Statut", "Assigné à", "H. est." });
    m_liste->header()->setDefaultAlignment(Qt::AlignLeft);
    m_liste->setAlternatingRowColors(true);
    m_liste->setContextMenuPolicy(Qt::CustomContextMenu);
    m_liste->setUniformRowHeights(true);

    // Vue Kanban.
    m_kanban = new KanbanTableau;

    m_vues = new QStackedWidget;
    m_vues->addWidget(m_liste);
    m_vues->addWidget(m_kanban);
    m_vues->setCurrentWidget(m_kanban);

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 14, 24, 18);
    l->setSpacing(10);
    l->addWidget(boutonRetour, 0, Qt::AlignLeft);
    l->addWidget(m_titre);
    l->addWidget(entete);
    l->addLayout(barre);
    l->addWidget(m_vues, 1);

    connect(boutonRetour, &QPushButton::clicked, this, &EcranDetailProjet::retour);
    connect(m_boutonListe, &QPushButton::clicked, this, [this] { m_vues->setCurrentWidget(m_liste); });
    connect(m_boutonKanban, &QPushButton::clicked, this, [this] { m_vues->setCurrentWidget(m_kanban); });
    connect(m_ajouter, &QPushButton::clicked, this, [this] { ajouterTache(0); });
    connect(m_kanban, &KanbanTableau::ajouterSousTache, this, &EcranDetailProjet::ajouterTache);
    connect(m_kanban, &KanbanTableau::assigner, this, &EcranDetailProjet::assignerTache);
    connect(m_kanban, &KanbanTableau::carteDeposee, this, &EcranDetailProjet::deplacerTache);
    connect(m_kanban, &KanbanTableau::modifier, this, &EcranDetailProjet::modifierTache);
    connect(m_kanban, &KanbanTableau::retirerAssignation, this, &EcranDetailProjet::retirerAssignation);
    connect(m_kanban, &KanbanTableau::supprimer, this, &EcranDetailProjet::supprimerTache);
    connect(m_choixStatut, &QComboBox::activated, this, &EcranDetailProjet::changerStatutProjet);
    connect(m_supprimer, &QPushButton::clicked, this, &EcranDetailProjet::supprimerProjet);
    connect(m_gabarit, &QPushButton::clicked, this, &EcranDetailProjet::enregistrerGabarit);
    connect(m_liste, &QTreeWidget::customContextMenuRequested, this, &EcranDetailProjet::menuListe);
}

bool EcranDetailProjet::charger(int idProjet)
{
    const auto projet = ProjetControleur().ouvrir(idProjet);
    if (!projet) return false;
    m_projet = *projet;
    m_boutonKanban->setChecked(true);
    m_vues->setCurrentWidget(m_kanban);
    recharger();
    return true;
}

void EcranDetailProjet::recharger()
{
    if (const auto p = ProjetControleur().ouvrir(m_projet.id)) m_projet = *p;
    m_gestion = ProjetControleur::estResponsable(m_projet);
    m_taches = TacheControleur().lister(m_projet.id);
    const QMap<int, QString> numeros = TacheControleur::numeros(m_taches);

    const QMap<int, double> totaux = TacheControleur::totaux(m_taches);   // US-13 crit 3
    double estime = 0;
    for (const Tache& t : m_taches) if (t.idParent == 0) estime += totaux.value(t.id);
    const bool modifiable = ProjetControleur::peutModifier(m_projet);

    m_titre->setText(m_projet.code + " — " + m_projet.nom);
    m_gestionnaire->setText(ligne("Gestionnaire", m_projet.nomGestionnaire));
    m_statut->setText(modifiable ? ligne("Statut", "") : ligne("Statut", m_projet.statutAffiche()));
    m_choixStatut->setVisible(modifiable);
    m_choixStatut->setCurrentIndex(m_choixStatut->findData(m_projet.statut));
    m_avancement->setValue(TacheControleur::pourcentageTerminees(m_taches));
    m_gabarit->setVisible(m_gestion);
    m_supprimer->setVisible(modifiable);
    m_debut->setText(ligne("Date de début", m_projet.dateDebut.toString("yyyy-MM-dd")));
    m_fin->setText(ligne("Échéance", m_projet.dateFin.toString("yyyy-MM-dd")));
    m_budget->setText(ligne("Budget d'heures", heures(m_projet.heuresPrevues)));
    m_estime->setText(ligne("Heures estimées (tâches)", heures(estime)));
    m_ajouter->setVisible(m_gestion);

    remplirListe(numeros);
    m_kanban->afficher(m_projet, m_taches, numeros, m_gestion);
}

void EcranDetailProjet::remplirListe(const QMap<int, QString>& numeros)
{
    m_liste->clear();
    const QMap<int, double> totaux = TacheControleur::totaux(m_taches);
    QMap<int, QTreeWidgetItem*> items;
    for (const Tache& t : m_taches) {   // triées par id : le parent existe toujours avant l'enfant
        QTreeWidgetItem* parent = items.value(t.idParent, nullptr);
        auto* item = parent ? new QTreeWidgetItem(parent) : new QTreeWidgetItem(m_liste);
        item->setText(0, numeros.value(t.id));
        item->setText(1, t.titre);
        item->setText(2, "●  " + Statut::texte(t.statut));
        item->setForeground(2, couleurStatut(t.statut));
        item->setText(3, t.idAssigne ? t.nomAssigne : "—");
        item->setText(4, heures(totaux.value(t.id)));   // parent = somme des sous-tâches (US-13)
        item->setData(0, Qt::UserRole, t.id);
        items.insert(t.id, item);
    }
    m_liste->expandAll();
    for (int c = 0; c < 5; ++c) m_liste->resizeColumnToContents(c);
    m_liste->setColumnWidth(1, qMax(m_liste->columnWidth(1) + 40, 260));
}

Tache EcranDetailProjet::tache(int idTache) const
{
    for (const Tache& t : m_taches) if (t.id == idTache) return t;
    return Tache();
}

void EcranDetailProjet::ajouterTache(int idParent)
{
    DialogTache d(idParent ? tache(idParent).titre : QString(), this);
    while (d.exec() == QDialog::Accepted) {
        Tache t;
        t.idProjet = m_projet.id;
        t.idParent = idParent;
        t.titre = d.titre();
        t.description = d.description();
        t.heuresEstimees = d.heures();
        const ResultatTache r = TacheControleur().creer(t);
        if (r == ResultatTache::Succes) break;
        d.afficherErreur(TacheControleur::message(r));
    }
    recharger();
}

void EcranDetailProjet::assignerTache(int idTache)
{
    const Tache t = tache(idTache);
    // Employés actifs, sans celui déjà assigné (US-16 crit 1 et 2).
    DialogAssigner d(t.titre, TacheControleur().employesAssignables(idTache), 0, this);
    if (d.exec() != QDialog::Accepted) return;
    const ResultatTache r = TacheControleur().assigner(idTache, d.idChoisi());
    if (r != ResultatTache::Succes) QMessageBox::warning(this, "Assignation", TacheControleur::message(r));
    recharger();
}

void EcranDetailProjet::deplacerTache(int idTache, StatutTache vers)
{
    const ResultatTache r = TacheControleur().changerStatut(idTache, vers);
    if (r != ResultatTache::Succes) {
        QMessageBox::warning(this, "Déplacement refusé", TacheControleur::messageDeplacement(vers, r));
    }
    recharger();
}

void EcranDetailProjet::menuListe(const QPoint& position)
{
    QTreeWidgetItem* item = m_liste->itemAt(position);
    if (!item) return;
    const int idTache = item->data(0, Qt::UserRole).toInt();

    QMenu menu(this);
    if (m_gestion) {
        menu.addAction("Ajouter une sous-tâche", this, [this, idTache] { ajouterTache(idTache); });
        menu.addAction("Assigner un employé…", this, [this, idTache] { assignerTache(idTache); });
        if (tache(idTache).idAssigne)
            menu.addAction("Retirer l'assignation", this, [this, idTache] { retirerAssignation(idTache); });
        menu.addAction("Modifier…", this, [this, idTache] { modifierTache(idTache); });
        menu.addAction("Supprimer", this, [this, idTache] { supprimerTache(idTache); });
        menu.addSeparator();
    }
    QMenu* deplacer = menu.addMenu("Déplacer vers");
    for (StatutTache s : Statut::tous()) {
        if (s == tache(idTache).statut) continue;
        deplacer->addAction(Statut::texte(s), this, [this, idTache, s] { deplacerTache(idTache, s); });
    }
    menu.exec(m_liste->viewport()->mapToGlobal(position));
}

// ---------------- Sprint 5 ----------------

void EcranDetailProjet::modifierTache(int idTache)
{
    const Tache t = tache(idTache);
    DialogTache d(QString(), this);
    d.preRemplir(t);
    while (d.exec() == QDialog::Accepted) {
        const ResultatTache r = TacheControleur().modifier(idTache, d.titre(), d.description(), d.heures());
        if (r == ResultatTache::Succes) break;
        d.afficherErreur(TacheControleur::message(r));
    }
    recharger();
}

void EcranDetailProjet::retirerAssignation(int idTache)
{
    const Tache t = tache(idTache);
    if (QMessageBox::question(this, "Retirer l'assignation",
            "Retirer " + t.nomAssigne + " de « " + t.titre + " » ?\nSes heures déjà saisies sont conservées.")
        != QMessageBox::Yes) return;
    const ResultatTache r = TacheControleur().retirerAssignation(idTache);
    if (r != ResultatTache::Succes) QMessageBox::warning(this, "Assignation", TacheControleur::message(r));
    recharger();
}

void EcranDetailProjet::supprimerTache(int idTache)
{
    const Tache t = tache(idTache);
    if (QMessageBox::warning(this, "Supprimer la tâche",
            "Supprimer définitivement « " + t.titre + " », ses sous-tâches et leurs heures ?",
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) return;
    const ResultatTache r = TacheControleur().supprimer(idTache);
    if (r != ResultatTache::Succes) QMessageBox::warning(this, "Suppression", TacheControleur::message(r));
    recharger();
}

void EcranDetailProjet::changerStatutProjet()
{
    const ResultatProjet r = ProjetControleur().changerStatut(m_projet.id, m_choixStatut->currentData().toString());
    if (r != ResultatProjet::Succes) QMessageBox::warning(this, "Statut", ProjetControleur::message(r));
    recharger();
}

void EcranDetailProjet::supprimerProjet()
{
    if (QMessageBox::warning(this, "Supprimer le projet",
            "Supprimer définitivement " + m_projet.code + " — " + m_projet.nom + ", ses tâches et leurs heures ?",
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes) return;
    const ResultatProjet r = ProjetControleur().supprimer(m_projet.id);
    if (r != ResultatProjet::Succes) {
        QMessageBox::warning(this, "Suppression", ProjetControleur::message(r));
        return;
    }
    emit projetSupprime();
}

void EcranDetailProjet::enregistrerGabarit()
{
    bool ok = false;
    const QString nom = QInputDialog::getText(this, "Enregistrer comme gabarit", "Nom du gabarit :",
                                              QLineEdit::Normal, m_projet.nom, &ok);
    if (!ok) return;
    const ResultatGabarit r = GabaritControleur().enregistrerProjet(m_projet.id, nom);
    if (r == ResultatGabarit::Succes)
        QMessageBox::information(this, "Gabarit", "Le gabarit « " + nom.trimmed() + " » est enregistré (écran Modèles).");
    else
        QMessageBox::warning(this, "Gabarit", GabaritControleur::message(r));
}
