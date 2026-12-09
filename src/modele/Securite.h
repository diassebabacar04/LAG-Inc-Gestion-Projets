#pragma once

#include <QString>

// Version simple pour le sprint 3 : le mot de passe est stocké et comparé tel quel.
// Pour respecter ENF-03 plus tard, on changera SEULEMENT ces deux fonctions.
namespace Securite {
    QString hacher(const QString& motDePasse);
    bool verifier(const QString& motDePasse, const QString& motDePasseStocke);
}
