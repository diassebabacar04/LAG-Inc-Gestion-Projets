#pragma once
// Petites fenêtres de saisie (Babacar) : inscription, projet, tâche, assignation.

#include <QDialog>
#include <QList>
#include "modele/Projet.h"
#include "modele/Utilisateur.h"

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QTextEdit;

// « Créer un compte » depuis l'écran de connexion. Envoie la demande à la validation.
class DialogInscription : public QDialog {
    Q_OBJECT
public:
    explicit DialogInscription(QWidget* parent = nullptr);
private:
    void envoyer();
    QLineEdit *m_nom, *m_prenom, *m_courriel, *m_motDePasse;
    QLabel* m_message;
};

// « + Nouveau projet » (gestionnaire). Crée le projet par le contrôleur.
class DialogProjet : public QDialog {
    Q_OBJECT
public:
    explicit DialogProjet(QWidget* parent = nullptr);
    int idProjetCree() const { return m_idCree; }
private:
    void creer();
    QLineEdit *m_code, *m_nom;
    QTextEdit* m_description;
    QDoubleSpinBox* m_heures;
    QDateEdit *m_debut, *m_fin;
    QLabel* m_message;
    int m_idCree = 0;
};

// « + Ajouter une tâche » ou « Ajouter une sous-tâche ».
class DialogTache : public QDialog {
    Q_OBJECT
public:
    // titreParent vide = tâche de 1er niveau.
    DialogTache(const QString& titreParent, QWidget* parent = nullptr);
    QString titre() const;
    QString description() const;
    double heures() const;
    void afficherErreur(const QString& texte);
private:
    QLineEdit* m_titre;
    QTextEdit* m_description;
    QDoubleSpinBox* m_heures;
    QLabel* m_message;
};

// « Assigner un employé » : liste des employés actifs seulement (US-16).
class DialogAssigner : public QDialog {
    Q_OBJECT
public:
    DialogAssigner(const QString& titreTache, const QList<Utilisateur>& employes,
                   int idActuel, QWidget* parent = nullptr);
    int idChoisi() const;
private:
    QComboBox* m_employes;
};
