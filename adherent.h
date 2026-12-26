// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include "element.h"

// Un adherent de la bibliotheque.
class Adherent : public Element
{
private:
    int idAdherent;        // Id dans la base. -1 = pas encore enregistre.
    QString nomAdherent;   // Nom de l'adherent.
    QString prenomAdherent; // Prenom de l'adherent.
    QString emailAdherent; // Email (optionnel).

public:
    // Cree un adherent vide.
    Adherent();

    // Cree un nouvel adherent. L'id sera donne par la base plus tard.
    Adherent(QString nom, QString prenom, QString email);

    // Cree un adherent deja present dans la base.
    Adherent(int id, QString nom, QString prenom, QString email);

    // Getters : on lit les valeurs privees.
    int getId();
    QString getNom();
    QString getPrenom();
    QString getEmail();

    // Setters : on change les valeurs privees.
    void setId(int id);
    void setNom(QString nom);
    void setPrenom(QString prenom);
    void setEmail(QString email);

    // true seulement si le nom et le prenom ne sont pas vides (redefinit Element).
    bool estValide() override;

    // Message d'erreur quand estValide() est false (redefinit Element).
    QString messageErreur() override;
};
