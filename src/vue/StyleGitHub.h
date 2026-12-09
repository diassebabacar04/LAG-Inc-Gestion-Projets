#pragma once
// Style de l'application, inspiré de GitHub (Babacar).

#include <QColor>
#include <QString>
#include "modele/StatutTache.h"

// Couleur de chaque colonne du Kanban (ronds de couleur comme sur GitHub Projects).
inline QColor couleurStatut(StatutTache s)
{
    switch (s) {
    case StatutTache::AFaire:   return QColor("#1a7f37");   // vert
    case StatutTache::Prete:    return QColor("#0969da");   // bleu
    case StatutTache::EnCours:  return QColor("#bf8700");   // jaune
    case StatutTache::EnRevue:  return QColor("#8250df");   // violet
    case StatutTache::Terminee: return QColor("#bc4c00");   // orange
    }
    return QColor("#59636e");
}

// Petite phrase sous le nom de la colonne, comme sur GitHub.
inline QString descriptionStatut(StatutTache s)
{
    switch (s) {
    case StatutTache::AFaire:   return "Pas encore commencée";
    case StatutTache::Prete:    return "Prête à être prise";
    case StatutTache::EnCours:  return "Travail en cours";
    case StatutTache::EnRevue:  return "En attente de relecture";
    case StatutTache::Terminee: return "Validée par le gestionnaire";
    }
    return "";
}

// Couleur d'avatar stable pour des initiales (comme les avatars GitHub).
inline QColor couleurAvatar(const QString& initiales)
{
    static const char* palette[] = { "#0969da", "#1a7f37", "#8250df", "#bc4c00", "#cf222e", "#1b7c83", "#9a6700" };
    uint somme = 0;
    for (QChar c : initiales) somme += c.unicode();
    return QColor(palette[somme % 7]);
}

inline const char* STYLE_APP = R"(
QWidget { font-family: "Segoe UI", "Helvetica Neue", Arial, sans-serif; font-size: 10pt; color: #1f2328; }
QMainWindow, #page { background: #ffffff; }

#menuLateral { background: #1b9ad6; }
#menuLateral QLabel { color: #ffffff; }
#menuLateral #nomUtilisateur { font-weight: 600; font-size: 10pt; }
#menuLateral #roleUtilisateur { color: #dbeffa; font-size: 9pt; }
#menuLateral QPushButton { color: #ffffff; background: transparent; border: none; padding: 9px 12px;
                           font-weight: 600; text-align: left; border-radius: 6px; }
#menuLateral QPushButton:hover { background: rgba(255,255,255,0.18); }
#menuLateral QPushButton:checked { background: rgba(255,255,255,0.30); }
#menuLateral #boutonDeconnexion { background: #e6eef3; color: #1f2328; text-align: center; }

QPushButton { background: #f6f8fa; border: 1px solid #d0d7de; border-radius: 6px; padding: 5px 14px; font-weight: 500; }
QPushButton:hover { background: #eef1f4; }
QPushButton:disabled { color: #8c959f; }
QPushButton#primaire { background: #1f883d; color: #ffffff; border-color: #1a7f37; font-weight: 600; }
QPushButton#primaire:hover { background: #1a7f37; }
QPushButton#danger { color: #cf222e; }
QPushButton#lien { background: transparent; border: none; color: #0969da; padding: 2px; }
QPushButton#lien:hover { text-decoration: underline; }
QPushButton#bascule:checked { background: #0969da; color: #ffffff; border-color: #0969da; }

QLineEdit, QTextEdit, QDoubleSpinBox, QDateEdit, QComboBox {
    background: #ffffff; border: 1px solid #d0d7de; border-radius: 6px; padding: 4px 8px; min-height: 22px; }
QLineEdit:focus, QTextEdit:focus, QDoubleSpinBox:focus, QDateEdit:focus, QComboBox:focus { border: 1px solid #0969da; }

QTableWidget, QTreeWidget { border: 1px solid #d0d7de; border-radius: 6px; gridline-color: #eaeef2;
    selection-background-color: #ddf4ff; selection-color: #1f2328; alternate-background-color: #f6f8fa; }
QTreeWidget::item { height: 28px; }
QHeaderView::section { background: #f6f8fa; border: none; border-bottom: 1px solid #d0d7de;
    padding: 6px 8px; font-weight: 600; }

#titrePage { font-size: 18pt; font-weight: 600; }
#sousTitre { color: #59636e; }
#message { color: #cf222e; }
#carteConnexion, #enteteProjet { background: #ffffff; border: 1px solid #d0d7de; border-radius: 8px; }
#enteteProjet QLabel { padding: 1px; }

#colonneKanban { background: #f6f8fa; border: 1px solid #d0d7de; border-radius: 8px; }
#nomColonne { font-weight: 600; }
#compteurColonne { background: #e6e9ed; border-radius: 9px; padding: 0px 7px; color: #59636e; font-size: 9pt; }
#descriptionColonne { color: #59636e; font-size: 9pt; }
ColonneKanban { background: transparent; border: none; }
ColonneKanban::item { background: transparent; border: none; }
ColonneKanban::item:selected { background: transparent; }

#carte { background: #ffffff; border: 1px solid #d0d7de; border-radius: 6px; }
#carte:hover { border: 1px solid #8c959f; }
#refCarte { color: #59636e; font-size: 8.5pt; }
#titreCarte { font-weight: 600; }
#pastille { background: #ffffff; border: 1px solid #d0d7de; border-radius: 9px; padding: 0px 7px;
            color: #59636e; font-size: 8.5pt; }
#pastilleParent { background: #ddf4ff; border-radius: 9px; padding: 0px 7px; color: #0550ae; font-size: 8.5pt; }
#boutonPlus { background: transparent; border: none; color: #59636e; font-size: 12pt; padding: 0px 4px; }
#boutonPlus:hover { background: #eaeef2; border-radius: 4px; }
#boutonPlus::menu-indicator { image: none; width: 0px; }
)";
