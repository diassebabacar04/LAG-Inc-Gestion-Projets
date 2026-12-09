#include "GraphiqueBarres.h"

#include <QPainter>

GraphiqueBarres::GraphiqueBarres(QWidget* parent) : QWidget(parent)
{
    setMinimumHeight(210);
}

void GraphiqueBarres::definir(const QString& titre, const QList<Barre>& barres,
                              const QString& legende1, const QString& legende2)
{
    m_titre = titre;
    m_barres = barres;
    m_legende1 = legende1;
    m_legende2 = legende2;
    update();
}

void GraphiqueBarres::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF cadre = rect().adjusted(0, 0, -1, -1);
    p.setPen(QColor("#d0d7de"));
    p.setBrush(Qt::white);
    p.drawRoundedRect(cadre, 8, 8);

    QFont f = font();
    f.setBold(true);
    p.setFont(f);
    p.setPen(QColor("#1f2328"));
    p.drawText(QRectF(14, 8, width() - 28, 22), Qt::AlignLeft | Qt::AlignVCenter, m_titre);

    // Légende en haut à droite.
    f.setBold(false);
    p.setFont(f);
    int x = width() - 14;
    const QList<QPair<QString, QColor>> legendes = { { m_legende2, QColor("#1b9ad6") }, { m_legende1, QColor("#afb8c1") } };
    for (const auto& l : legendes) {
        if (l.first.isEmpty()) continue;
        const int w = p.fontMetrics().horizontalAdvance(l.first);
        x -= w;
        p.setPen(QColor("#59636e"));
        p.drawText(QRectF(x, 8, w, 22), Qt::AlignVCenter, l.first);
        x -= 16;
        p.fillRect(QRectF(x, 13, 11, 11), l.second);
        x -= 16;
    }

    if (m_barres.isEmpty()) {
        p.setPen(QColor("#59636e"));
        p.drawText(rect(), Qt::AlignCenter, "Aucune heure à afficher.");
        return;
    }

    double max = 1;
    for (const Barre& b : m_barres) max = qMax(max, qMax(b.valeur1, b.valeur2));

    const double haut = 46, bas = height() - 30;
    const double largeurGroupe = (width() - 40.0) / m_barres.size();
    const bool deux = m_barres.first().valeur1 >= 0;
    const double largeurBarre = qMin(46.0, largeurGroupe / (deux ? 3.0 : 2.0));

    p.setPen(QColor("#57606a"));
    p.drawLine(QPointF(20, bas), QPointF(width() - 20, bas));

    for (int i = 0; i < m_barres.size(); ++i) {
        const Barre& b = m_barres.at(i);
        const double centre = 20 + largeurGroupe * (i + 0.5);
        auto dessiner = [&](double valeur, double gauche, const QColor& couleur) {
            const double h = (bas - haut) * valeur / max;
            const QRectF r(gauche, bas - h, largeurBarre, h);
            p.fillRect(r, couleur);
            p.setPen(couleur == QColor("#cf222e") ? couleur : QColor("#1f2328"));
            p.drawText(QRectF(gauche - 20, bas - h - 18, largeurBarre + 40, 16), Qt::AlignCenter,
                       QString::number(valeur, 'g', 6) + " h");
        };
        if (deux) {
            dessiner(b.valeur1, centre - largeurBarre - 2, QColor("#afb8c1"));
            dessiner(b.valeur2, centre + 2, b.couleur2);
        } else {
            dessiner(b.valeur2, centre - largeurBarre / 2, b.couleur2);
        }
        QFont g = font();
        g.setBold(true);
        p.setFont(g);
        p.setPen(QColor("#1f2328"));
        p.drawText(QRectF(centre - largeurGroupe / 2, bas + 4, largeurGroupe, 20), Qt::AlignCenter, b.etiquette);
        p.setFont(font());
    }
}
