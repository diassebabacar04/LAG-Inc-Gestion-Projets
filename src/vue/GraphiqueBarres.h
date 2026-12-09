#pragma once

#include <QColor>
#include <QList>
#include <QWidget>

// Un groupe de barres : une étiquette (ex. « PRJ-001 ») et une ou deux valeurs.
struct Barre {
    QString etiquette;
    double valeur1 = -1;          // barre grise (estimées) ; -1 = pas de barre grise
    double valeur2 = 0;           // barre de couleur (réelles, ou heures)
    QColor couleur2 = QColor("#1b9ad6");
};

// Graphique en barres très simple, dessiné à la main (mockup figure 7, US-29 crit 2).
class GraphiqueBarres : public QWidget {
    Q_OBJECT
public:
    explicit GraphiqueBarres(QWidget* parent = nullptr);
    void definir(const QString& titre, const QList<Barre>& barres,
                 const QString& legende1 = "", const QString& legende2 = "");

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_titre, m_legende1, m_legende2;
    QList<Barre> m_barres;
};
