#pragma once

#include <QWidget>

class QLabel;
class QLineEdit;

// Écran de connexion (mockup figure 1). Appelle AuthControleur (Aziz).
class EcranConnexion : public QWidget {
    Q_OBJECT
public:
    explicit EcranConnexion(QWidget* parent = nullptr);
    void vider();

signals:
    void connecte();

private:
    void seConnecter();

    QLineEdit* m_courriel;
    QLineEdit* m_motDePasse;
    QLabel* m_message;
};
