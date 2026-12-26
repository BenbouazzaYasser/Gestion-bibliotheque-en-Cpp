#include "emprunt.h"

// Constructeur vide : on met des valeurs par defaut.
Emprunt::Emprunt()
    : idEmprunt(-1), idLivre(-1), idAdherent(-1), dateEmprunt(""), dateRetour("")
{
}

// Cree un nouvel emprunt. L'id reste -1 tant que la base ne l'a pas enregistre.
Emprunt::Emprunt(int livre, int adherent, QString dateEmp, QString dateRet)
    : idEmprunt(-1), idLivre(livre), idAdherent(adherent), dateEmprunt(dateEmp), dateRetour(dateRet)
{
}

// Cree un emprunt qui existe deja dans la base.
Emprunt::Emprunt(int id, int livre, int adherent, QString dateEmp, QString dateRet)
    : idEmprunt(id), idLivre(livre), idAdherent(adherent), dateEmprunt(dateEmp), dateRetour(dateRet)
{
}

// Renvoie l'id.
int Emprunt::getId()
{
    return idEmprunt;
}

// Renvoie l'id du livre.
int Emprunt::getIdLivre()
{
    return idLivre;
}

// Renvoie l'id de l'adherent.
int Emprunt::getIdAdherent()
{
    return idAdherent;
}

// Renvoie la date d'emprunt.
QString Emprunt::getDateEmprunt()
{
    return dateEmprunt;
}

// Renvoie la date de retour (vide si pas encore retourne).
QString Emprunt::getDateRetour()
{
    return dateRetour;
}

// Change l'id.
void Emprunt::setId(int id)
{
    idEmprunt = id;
}

// Change l'id du livre.
void Emprunt::setIdLivre(int livre)
{
    idLivre = livre;
}

// Change l'id de l'adherent.
void Emprunt::setIdAdherent(int adherent)
{
    idAdherent = adherent;
}

// Change la date d'emprunt.
void Emprunt::setDateEmprunt(QString dateEmp)
{
    dateEmprunt = dateEmp;
}

// Change la date de retour.
void Emprunt::setDateRetour(QString dateRet)
{
    dateRetour = dateRet;
}

// Un emprunt est valide si le livre et l'adherent existent (ids > 0)
// et si la date d'emprunt est presente.
bool Emprunt::estValide()
{
    if (idLivre <= 0 || idAdherent <= 0) {
        return false;
    }

    if (dateEmprunt.trimmed().isEmpty()) {
        return false;
    }

    return true;
}

// Message affiche quand estValide() renvoie false.
QString Emprunt::messageErreur()
{
    if (idLivre <= 0 || idAdherent <= 0) {
        return "Ids de livre et d'adherent invalides.";
    }

    if (dateEmprunt.trimmed().isEmpty()) {
        return "Date d'emprunt obligatoire.";
    }

    // Aucun probleme : pas de message.
    return "";
}

// L'emprunt est en cours tant que la date de retour est vide.
bool Emprunt::estEnCours()
{
    return dateRetour.trimmed().isEmpty();
}
