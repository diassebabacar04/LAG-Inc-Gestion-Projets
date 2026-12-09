#include "ColonneKanban.h"

#include <QDrag>
#include <QDragEnterEvent>
#include <QLayout>
#include <QMimeData>
#include <QPainter>
#include "CarteKanban.h"

namespace {
const char* MIME_TACHE = "application/x-lag-tache";
}

ColonneKanban::ColonneKanban(StatutTache statut, QWidget* parent)
    : QListWidget(parent), m_statut(statut)
{
    setDragEnabled(true);
    setAcceptDrops(true);
    setDropIndicatorShown(false);
    setDragDropMode(QAbstractItemView::DragDrop);
    setDefaultDropAction(Qt::MoveAction);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setSpacing(4);
    setFocusPolicy(Qt::NoFocus);
}

void ColonneKanban::ajouterCarte(CarteKanban* carte)
{
    auto* item = new QListWidgetItem(this);
    item->setData(Qt::UserRole, carte->idTache());
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled);
    setItemWidget(item, carte);
    ajusterCartes();
}

// Largeur des cartes = largeur de la colonne ; hauteur selon le texte.
void ColonneKanban::ajusterCartes()
{
    const int largeur = qMax(120, viewport()->width() - 2 * spacing() - 2);
    for (int i = 0; i < count(); ++i) {
        QListWidgetItem* it = item(i);
        QWidget* carte = itemWidget(it);
        if (!carte) continue;
        carte->setFixedWidth(largeur);
        const int hauteur = carte->layout()->hasHeightForWidth()
            ? carte->layout()->totalHeightForWidth(largeur)
            : carte->sizeHint().height();
        it->setSizeHint(QSize(largeur, hauteur));
    }
}

void ColonneKanban::resizeEvent(QResizeEvent* event)
{
    QListWidget::resizeEvent(event);
    ajusterCartes();
}

void ColonneKanban::startDrag(Qt::DropActions)
{
    QListWidgetItem* it = currentItem();
    if (!it) return;

    auto* mime = new QMimeData;
    mime->setData(MIME_TACHE, QByteArray::number(it->data(Qt::UserRole).toInt()));

    auto* drag = new QDrag(this);
    drag->setMimeData(mime);
    if (QWidget* carte = itemWidget(it)) {
        QPixmap image = carte->grab();
        drag->setPixmap(image);
        drag->setHotSpot(QPoint(image.width() / 2, 12));
    }
    drag->exec(Qt::MoveAction);   // la carte reste en place : l'écran recharge après le dépôt
}

void ColonneKanban::surligner(bool actif)
{
    setStyleSheet(actif ? "ColonneKanban { background: #ddf4ff; border-radius: 6px; }" : "");
}

void ColonneKanban::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasFormat(MIME_TACHE)) {
        surligner(true);
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void ColonneKanban::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData()->hasFormat(MIME_TACHE)) event->acceptProposedAction();
    else event->ignore();
}

void ColonneKanban::dragLeaveEvent(QDragLeaveEvent* event)
{
    surligner(false);
    QListWidget::dragLeaveEvent(event);
}

void ColonneKanban::dropEvent(QDropEvent* event)
{
    surligner(false);
    if (!event->mimeData()->hasFormat(MIME_TACHE)) { event->ignore(); return; }
    const int idTache = event->mimeData()->data(MIME_TACHE).toInt();
    event->acceptProposedAction();
    emit carteDeposee(idTache, m_statut);   // connexion en file : traité après la fin du glisser
}
