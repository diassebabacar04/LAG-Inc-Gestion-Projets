#pragma once

#include <QWidget>

class QPushButton;
class QTableWidget;

// Liste des projets (mockup figure 2) + « + Nouveau projet » pour le gestionnaire.
class EcranProjets : public QWidget {
    Q_OBJECT
public:
    explicit EcranProjets(QWidget* parent = nullptr);
    void recharger();

signals:
    void projetChoisi(int idProjet);

private:
    QTableWidget* m_table;
    QPushButton* m_nouveau;
};
