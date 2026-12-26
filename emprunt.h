// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include "element.h"

// Un emprunt de livre par un adherent.
class Emprunt : public Element
{
private:
    int idEmprunt;          // Id dans la base. -1 = pas encore enregistre.
    int idLivre;            // Id du livre emprunte.
    int idAdherent;         // Id de l'adherent qui emprunte.
    QString dateEmprunt;    // Date d'emprunt, format "yyyy-MM-dd".
    QString dateRetour;     // Date de retour. Vide = pas encore retourne.

public:
    // Cree un emprunt vide.
    Emprunt();

    // Cree un nouvel emprunt. L'id sera donne par la base plus tard.
    Emprunt(int livre, int adherent, QString dateEmp, QString dateRet = "");

    // Cree un emprunt deja present dans la base.
    Emprunt(int id, int livre, int adherent, QString dateEmp, QString dateRet);

    // Getters : on lit les valeurs privees.
    int getId();
    int getIdLivre();
    int getIdAdherent();
    QString getDateEmprunt();
    QString getDateRetour();

    // Setters : on change les valeurs privees.
    void setId(int id);
    void setIdLivre(int livre);
    void setIdAdherent(int adherent);
    void setDateEmprunt(QString dateEmp);
    void setDateRetour(QString dateRet);

    // true si les ids sont positifs et la date d'emprunt presente (redefinit Element).
    bool estValide() override;

    // Message d'erreur quand estValide() est false (redefinit Element).
    QString messageErreur() override;

    // true si le livre n'a pas encore ete retourne.
    bool estEnCours();
};
