#pragma once
#include <QWidget>

namespace Ui { class EcranConnexion; }

// VUE : écran de connexion (US-01).
// Il est affiché à l'intérieur de FenetrePrincipale, avant que le menu apparaisse.
class EcranConnexion : public QWidget
{
    Q_OBJECT

public:
    explicit EcranConnexion(QWidget *parent = nullptr);
    ~EcranConnexion();

    // Vide les champs et le message d'erreur (appelé après une déconnexion)
    void reinitialiser();

signals:
    // Émis quand AuthControleur::connecter a réussi.
    // FenetrePrincipale lit alors l'utilisateur dans la Session.
    void connexionReussie();

private slots:
    void onConnexionClique();
    void effacerErreur();

private:
    Ui::EcranConnexion *ui;
};
