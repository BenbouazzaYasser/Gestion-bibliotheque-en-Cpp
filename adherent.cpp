#include "adherent.h"

// Constructeur vide : on met des valeurs par defaut.
Adherent::Adherent()
    : idAdherent(-1), nomAdherent(""), prenomAdherent(""), emailAdherent("")
{
}

// Cree un nouvel adherent. L'id reste -1 tant que la base ne l'a pas enregistre.
Adherent::Adherent(QString nom, QString prenom, QString email)
    : idAdherent(-1), nomAdherent(nom), prenomAdherent(prenom), emailAdherent(email)
{
}

// Cree un adherent qui existe deja dans la base.
Adherent::Adherent(int id, QString nom, QString prenom, QString email)
    : idAdherent(id), nomAdherent(nom), prenomAdherent(prenom), emailAdherent(email)
{
}

// Renvoie l'id.
int Adherent::getId()
{
    return idAdherent;
}

// Renvoie le nom.
QString Adherent::getNom()
{
    return nomAdherent;
}

// Renvoie le prenom.
QString Adherent::getPrenom()
{
    return prenomAdherent;
}

// Renvoie l'email.
QString Adherent::getEmail()
{
    return emailAdherent;
}

// Change l'id.
void Adherent::setId(int id)
{
    idAdherent = id;
}

// Change le nom.
void Adherent::setNom(QString nom)
{
    nomAdherent = nom;
}

// Change le prenom.
void Adherent::setPrenom(QString prenom)
{
    prenomAdherent = prenom;
}

// Change l'email.
void Adherent::setEmail(QString email)
{
    emailAdherent = email;
}

// Un adherent est valide si le nom et le prenom ne sont pas vides.
bool Adherent::estValide()
{
    // trimmed() enleve les espaces au debut et a la fin.
    if (nomAdherent.trimmed().isEmpty()) {
        return false;
    }

    if (prenomAdherent.trimmed().isEmpty()) {
        return false;
    }

    return true;
}

// Message affiche quand estValide() renvoie false.
QString Adherent::messageErreur()
{
    if (nomAdherent.trimmed().isEmpty()) {
        return "Nom obligatoire.";
    }

    if (prenomAdherent.trimmed().isEmpty()) {
        return "Prenom obligatoire.";
    }

    // Aucun probleme : pas de message.
    return "";
}
