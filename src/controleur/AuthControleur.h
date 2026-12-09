#pragma once

#include <QString>

enum class ResultatConnexion { Succes, Echec, EnAttente, ErreurBD };
enum class ResultatInscription { Succes, ChampsManquants, CourrielInvalide, CourrielDejaUtilise, ErreurBD };
enum class ResultatMotDePasse { Succes, NonConnecte, AncienIncorrect, ConfirmationDifferente, IdentiqueAncien, TropFaible, ErreurBD };

// Connexion, déconnexion (US-01) et inscription (sprint 4).
class AuthControleur {
public:
    ResultatConnexion connecter(const QString& courriel, const QString& motDePasse);
    void deconnecter();

    // Crée une demande d'inscription, validée ensuite par l'administrateur.
    ResultatInscription inscrire(const QString& nom, const QString& prenom,
                                 const QString& courriel, const QString& motDePasse);

    // US-03 : l'ancien mot de passe est demandé, le nouveau saisi deux fois.
    // Nouveau : différent de l'ancien, au moins 8 caractères, une majuscule, une minuscule et un symbole.
    ResultatMotDePasse changerMotDePasse(const QString& ancien, const QString& nouveau, const QString& confirmation);
    static bool motDePasseFort(const QString& motDePasse);
    static QString message(ResultatMotDePasse resultat);

    // Textes à afficher (vide si succès de connexion).
    // Même message pour un compte inconnu, désactivé ou un mauvais mot de passe (ENF-07).
    static QString message(ResultatConnexion resultat);
    static QString message(ResultatInscription resultat);
};
