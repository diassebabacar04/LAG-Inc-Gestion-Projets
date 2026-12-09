#include "EcranFeuilleTemps.h"

#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include "GrilleSemaine.h"
#include "OutilsVue.h"
#include "controleur/Session.h"

EcranFeuilleTemps::EcranFeuilleTemps(QWidget* parent) : QWidget(parent)
{
    setObjectName("page");

    // En-tête : employé et navigation entre les semaines.
    m_employe = new QLabel;
    m_precedente = new QPushButton("◀");
    m_suivante = new QPushButton("▶");
    m_precedente->setToolTip("Semaine précédente");
    m_suivante->setToolTip("Semaine suivante");
    m_semaine = new QLabel;
    m_semaine->setStyleSheet("font-weight: 600;");
    auto* entete = new QHBoxLayout;
    entete->addWidget(m_employe);
    entete->addStretch();
    entete->addWidget(m_precedente);
    entete->addWidget(m_semaine);
    entete->addWidget(m_suivante);

    m_rejet = bandeau("", true);   // commentaire de rejet en haut de la feuille (US-25 crit 3)
    m_grille = new GrilleSemaine;

    // Nouvelle saisie.
    auto* cadre = new QFrame;
    cadre->setObjectName("enteteProjet");
    m_tache = new QComboBox;
    m_date = new QDateEdit;
    m_date->setCalendarPopup(true);
    m_date->setDisplayFormat("yyyy-MM-dd");
    m_heures = new QDoubleSpinBox;
    m_heures->setRange(0, 24);
    m_heures->setDecimals(1);
    m_heures->setSingleStep(0.5);
    m_heures->setSuffix(" h");
    m_note = new QLineEdit;
    m_note->setMaxLength(TempsControleur::COMMENTAIRE_MAX);
    m_note->setPlaceholderText("Optionnel (200 caractères au plus)");
    m_enregistrer = new QPushButton("Enregistrer la saisie");
    m_enregistrer->setObjectName("primaire");
    m_effacer = new QPushButton("Effacer la saisie");
    m_effacer->setObjectName("danger");
    m_message = new QLabel;
    m_message->setObjectName("message");

    auto* g = new QGridLayout(cadre);
    g->setContentsMargins(14, 10, 14, 10);
    g->addWidget(titreSection("Nouvelle saisie"), 0, 0, 1, 4);
    g->addWidget(new QLabel("Tâche"), 1, 0);  g->addWidget(m_tache, 1, 1);
    g->addWidget(new QLabel("Date"), 1, 2);   g->addWidget(m_date, 1, 3);
    g->addWidget(new QLabel("Heures"), 2, 0); g->addWidget(m_heures, 2, 1);
    g->addWidget(new QLabel("Note"), 2, 2);   g->addWidget(m_note, 2, 3);
    auto* boutons = new QHBoxLayout;
    boutons->addWidget(m_message, 1);
    boutons->addWidget(m_effacer);
    boutons->addWidget(m_enregistrer);
    g->addLayout(boutons, 3, 0, 1, 4);
    g->setColumnStretch(1, 1);
    g->setColumnStretch(3, 1);

    // Statut et soumission.
    m_statut = new QLabel;
    m_soumettre = new QPushButton("Soumettre pour approbation");
    m_soumettre->setObjectName("primaire");
    auto* bas = new QHBoxLayout;
    bas->addWidget(m_statut);
    bas->addStretch();
    bas->addWidget(m_soumettre);

    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(24, 20, 24, 20);
    l->setSpacing(10);
    l->addWidget(titrePage("Feuille de temps"));
    l->addLayout(entete);
    l->addWidget(m_rejet);
    l->addWidget(m_grille, 1);
    l->addWidget(cadre);
    l->addLayout(bas);
    l->addWidget(sousTitre("Les tâches fermées ne peuvent plus recevoir d'heures. "
                           "Un jour ouvrable sans heure est surligné en orange. Cliquez une case pour la modifier."));

    connect(m_precedente, &QPushButton::clicked, this, [this] { allerA(m_lundi.addDays(-7)); });
    connect(m_suivante, &QPushButton::clicked, this, [this] { allerA(m_lundi.addDays(7)); });
    connect(m_enregistrer, &QPushButton::clicked, this, &EcranFeuilleTemps::enregistrer);
    connect(m_effacer, &QPushButton::clicked, this, &EcranFeuilleTemps::effacer);
    connect(m_soumettre, &QPushButton::clicked, this, &EcranFeuilleTemps::soumettre);
    connect(m_grille, &QTableWidget::cellClicked, this, &EcranFeuilleTemps::celluleChoisie);

    m_lundi = TempsControleur::lundi(QDate::currentDate());
}

void EcranFeuilleTemps::allerA(const QDate& jour)
{
    m_lundi = TempsControleur::lundi(jour);
    recharger();
}

void EcranFeuilleTemps::recharger()
{
    TempsControleur tc;
    const QDate aujourdhui = QDate::currentDate();
    m_feuille = tc.feuille(m_lundi);
    m_lignes = tc.lignes(m_feuille);
    const bool ouverte = TempsControleur::estModifiable(m_feuille);

    const QLocale fr(QLocale::French);
    m_employe->setText("Employé : " + Session::instance().utilisateur().nomAffiche());
    m_semaine->setText(QString("Semaine %1 : %2 – %3").arg(m_lundi.weekNumber())
                           .arg(fr.toString(m_lundi, "d MMM"), fr.toString(m_feuille.finSemaine(), "d MMM yyyy")));
    m_suivante->setEnabled(m_lundi.addDays(7) <= aujourdhui);

    m_rejet->setVisible(m_feuille.statut == "Rejetee");
    m_rejet->setText("Feuille rejetée par " + m_feuille.nomValidateur + " : « " + m_feuille.commentaireRejet
                     + " »  Corrigez puis soumettez de nouveau.");

    m_grille->afficher(m_lundi, m_lignes, ouverte, aujourdhui);

    // Choix de la saisie : seulement les tâches où l'on peut encore saisir (US-20, US-21).
    m_tache->clear();
    for (const LigneFeuille& ligne : m_lignes) {
        if (ligne.modifiable) m_tache->addItem(ligne.tache.codeProjet + " · " + ligne.tache.titre, ligne.tache.id);
    }
    m_date->setDateRange(m_lundi, qMin(m_feuille.finSemaine(), aujourdhui));   // pas de date future
    m_date->setDate(qMin(m_feuille.finSemaine(), aujourdhui));
    m_heures->setValue(0);
    m_note->clear();
    m_message->clear();
    for (QWidget* w : std::initializer_list<QWidget*>{ m_tache, m_date, m_heures, m_note, m_enregistrer, m_effacer })
        w->setEnabled(ouverte && m_tache->count() > 0 && m_lundi <= aujourdhui);

    const QString couleur = m_feuille.statut == "Approuvee" ? "#1a7f37"
                          : m_feuille.statut == "Rejetee"   ? "#cf222e" : "#9a6700";
    QString texte = "Statut : " + m_feuille.statutAffiche();
    if (m_feuille.statut == "Brouillon") texte += " (non soumise)";
    if (m_feuille.statut == "Soumise")   texte += " (en attente d'approbation)";
    if (m_feuille.statut == "Approuvee")
        texte += " par " + m_feuille.nomValidateur + " le " + m_feuille.dateDecision.toString("yyyy-MM-dd HH:mm") + " — verrouillée";
    m_statut->setText(texte);
    m_statut->setStyleSheet("font-weight: 600; color: " + couleur + ";");
    m_soumettre->setVisible(ouverte);
    m_soumettre->setEnabled(m_feuille.total > 0);
}

void EcranFeuilleTemps::celluleChoisie(int ligne, int colonne)
{
    const int idTache = m_grille->idTache(ligne);
    const QDate jour = m_grille->jour(colonne);
    if (!idTache || !jour.isValid() || !m_tache->isEnabled()) return;
    m_tache->setCurrentIndex(m_tache->findData(idTache));
    if (jour <= m_date->maximumDate()) m_date->setDate(jour);
    for (const LigneFeuille& l : m_lignes) {
        if (l.tache.id != idTache) continue;
        m_heures->setValue(l.heures.value(jour));
        m_note->setText(l.commentaires.value(jour));
    }
}

void EcranFeuilleTemps::enregistrer()
{
    if (m_heures->value() == 0) { effacer(); return; }
    const ResultatTemps r = TempsControleur().saisir(m_date->date(), m_tache->currentData().toInt(),
                                                     m_heures->value(), m_note->text());
    if (r != ResultatTemps::Succes) { m_message->setText(TempsControleur::message(r)); return; }
    recharger();
}

void EcranFeuilleTemps::effacer()
{
    // L'effacement d'une saisie demande une confirmation (US-23 crit 2).
    if (QMessageBox::question(this, "Effacer la saisie",
            "Effacer les heures de « " + m_tache->currentText() + " » le " + m_date->date().toString("yyyy-MM-dd") + " ?")
        != QMessageBox::Yes) return;
    const ResultatTemps r = TempsControleur().saisir(m_date->date(), m_tache->currentData().toInt(), 0);
    if (r != ResultatTemps::Succes) { m_message->setText(TempsControleur::message(r)); return; }
    recharger();
}

void EcranFeuilleTemps::soumettre()
{
    if (QMessageBox::question(this, "Soumettre la feuille",
            QString("Soumettre %1 h pour approbation ?\nLa feuille ne sera plus modifiable sauf si elle est rejetée.")
                .arg(m_feuille.total)) != QMessageBox::Yes) return;
    const ResultatTemps r = TempsControleur().soumettre(m_lundi);
    if (r != ResultatTemps::Succes) QMessageBox::warning(this, "Feuille de temps", TempsControleur::message(r));
    recharger();
}
