#include "Session.h"

Session& Session::instance()
{
    static Session session;
    return session;
}

void Session::ouvrir(const Utilisateur& u)
{
    m_utilisateur = u;
    m_connecte = true;
}

void Session::fermer()
{
    m_utilisateur = Utilisateur();
    m_connecte = false;
}

bool Session::estConnecte() const
{
    return m_connecte;
}

const Utilisateur& Session::utilisateur() const
{
    return m_utilisateur;
}
