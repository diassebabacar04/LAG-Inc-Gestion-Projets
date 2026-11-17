#pragma once

#include "../modele/Utilisateur.h"

// L'utilisateur connecté. Une seule session pour toute l'application.
class Session {
public:
    static Session& instance();

    void ouvrir(const Utilisateur& u);
    void fermer();
    bool estConnecte() const;
    const Utilisateur& utilisateur() const;

private:
    Session() = default;
    Utilisateur m_utilisateur;
    bool m_connecte = false;
};
