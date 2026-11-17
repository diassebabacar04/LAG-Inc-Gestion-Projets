#include "Securite.h"

namespace Securite {

QString hacher(const QString& motDePasse)
{
    return motDePasse;   // sprint 3 : pas de hachage
}

bool verifier(const QString& motDePasse, const QString& motDePasseStocke)
{
    return !motDePasse.isEmpty() && hacher(motDePasse) == motDePasseStocke;
}

}
