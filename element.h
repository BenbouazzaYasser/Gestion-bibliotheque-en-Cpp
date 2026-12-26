// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include <QString>

// Classe abstraite commune aux objets metier (Livre, Adherent, Emprunt).
// Le destructeur est virtuel pour que la suppression via un Element& soit correcte.
class Element
{
public:
    virtual ~Element() {}

    // A redefinir dans chaque sous-classe.
    virtual bool estValide() = 0;
    virtual QString messageErreur() = 0;
};
