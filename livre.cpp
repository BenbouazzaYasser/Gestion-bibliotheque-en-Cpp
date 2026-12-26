#include "livre.h"

// Constructeur vide : on met des valeurs par defaut.
Livre::Livre()
    : idLivre(-1), titreLivre(""), auteurLivre(""), disponible(true)
{
}

// Cree un nouveau livre. L'id reste -1 tant que la base ne l'a pas enregistre.
Livre::Livre(QString titre, QString auteur, bool dispo)
    : idLivre(-1), titreLivre(titre), auteurLivre(auteur), disponible(dispo)
{
}

// Cree un livre qui existe deja dans la base.
Livre::Livre(int id, QString titre, QString auteur, bool dispo)
    : idLivre(id), titreLivre(titre), auteurLivre(auteur), disponible(dispo)
{
}

// Renvoie l'id.
int Livre::getId()
{
    return idLivre;
}

// Renvoie le titre.
QString Livre::getTitre()
{
    return titreLivre;
}

// Renvoie l'auteur.
QString Livre::getAuteur()
{
    return auteurLivre;
}

// Renvoie true si le livre est dispo.
bool Livre::getDisponible()
{
    return disponible;
}

// Change l'id.
void Livre::setId(int id)
{
    idLivre = id;
}

// Change le titre.
void Livre::setTitre(QString titre)
{
    titreLivre = titre;
}

// Change l'auteur.
void Livre::setAuteur(QString auteur)
{
    auteurLivre = auteur;
}

// Change la dispo.
void Livre::setDisponible(bool dispo)
{
    disponible = dispo;
}

// Un livre est valide si le titre et l'auteur ne sont pas vides.
bool Livre::estValide()
{
    // trimmed() enleve les espaces au debut et a la fin.
    if (titreLivre.trimmed().isEmpty()) {
        return false;
    }

    if (auteurLivre.trimmed().isEmpty()) {
        return false;
    }

    return true;
}

// Message affiche quand estValide() renvoie false.
QString Livre::messageErreur()
{
    if (titreLivre.trimmed().isEmpty()) {
        return "Titre obligatoire.";
    }

    if (auteurLivre.trimmed().isEmpty()) {
        return "Auteur obligatoire.";
    }

    // Aucun probleme : pas de message.
    return "";
}

// Transforme le bool en texte, car la colonne de la base est en TEXT.
QString Livre::getDisponibiliteTexte()
{
    if (disponible) {
        return "Oui";
    }

    return "Non";
}
