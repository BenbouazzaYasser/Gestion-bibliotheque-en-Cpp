// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include "element.h"

// Un livre de la bibliotheque.
class Livre : public Element
{
private:
    int idLivre;          // Id dans la base. -1 = pas encore enregistre.
    QString titreLivre;   // Titre du livre.
    QString auteurLivre;  // Auteur du livre.
    bool disponible;      // true = dispo, false = pas dispo.

public:
    // Cree un livre vide.
    Livre();

    // Cree un nouveau livre. L'id sera donne par la base plus tard.
    Livre(QString titre, QString auteur, bool dispo);

    // Cree un livre deja present dans la base.
    Livre(int id, QString titre, QString auteur, bool dispo);

    // Getters : on lit les valeurs privees.
    int getId();
    QString getTitre();
    QString getAuteur();
    bool getDisponible();

    // Setters : on change les valeurs privees.
    void setId(int id);
    void setTitre(QString titre);
    void setAuteur(QString auteur);
    void setDisponible(bool dispo);

    // true seulement si le titre et l'auteur ne sont pas vides (redefinit Element).
    bool estValide() override;

    // Message d'erreur quand estValide() est false (redefinit Element).
    QString messageErreur() override;

    // Transforme le bool en "Oui" ou "Non" pour le tableau et la base.
    QString getDisponibiliteTexte();
};
