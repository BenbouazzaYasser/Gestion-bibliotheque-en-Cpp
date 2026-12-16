// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include <QSqlDatabase>
#include <QString>

#include "livre.h"

// Gere la connexion SQLite et les requetes sur les livres.
class Database
{
private:
    QSqlDatabase db;  // Connexion SQLite.
    QString erreur;   // Dernier message d'erreur SQL.

public:
    Database();
    ~Database();

    // Ouvre le fichier de base. Par defaut : livres.db.
    bool ouvrir(QString chemin = "livres.db");

    // Cree la table Livres si elle n'existe pas.
    bool creerTables();

    // Ajoute un livre.
    bool ajouterLivre(Livre livre);

    // Supprime un livre avec son id.
    bool supprimerLivre(int id);

    // Renvoie la connexion pour le QSqlQueryModel.
    QSqlDatabase getDb();

    // Renvoie la derniere erreur.
    QString getErreur();
};
