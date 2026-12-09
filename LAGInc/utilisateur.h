#pragma once
#include <QString>

// MODÈLE : représente une ligne de la table UTILISATEUR en mémoire
class Utilisateur
{
public:
    Utilisateur() {}

    // Lecture des informations (getters)
    int     getId() const { return id; }
    QString getPrenom() const { return prenom; }
    QString getNom() const { return nom; }
    QString getCourriel() const { return courriel; }
    QString getMotDePasseHash() const { return motDePasseHash; }
    int     getIdRole() const { return idRole; }
    QString getStatutCompte() const { return statutCompte; }

    // Modification des informations (setters)
    void setId(int valeur) { id = valeur; }
    void setPrenom(const QString& valeur) { prenom = valeur; }
    void setNom(const QString& valeur) { nom = valeur; }
    void setCourriel(const QString& valeur) { courriel = valeur; }
    void setMotDePasseHash(const QString& valeur) { motDePasseHash = valeur; }
    void setIdRole(int valeur) { idRole = valeur; }
    void setStatutCompte(const QString& valeur) { statutCompte = valeur; }

private:
    int     id = 0;            // 0 = pas encore enregistré dans la base
    QString prenom;
    QString nom;
    QString courriel;
    QString motDePasseHash;    // jamais le mot de passe en clair !
    int     idRole = 3;        // 3 = EMPLOYE par défaut
    QString statutCompte = "EN_ATTENTE";
};