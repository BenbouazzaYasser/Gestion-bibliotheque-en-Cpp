#include "database.h"

#include <QSqlError>
#include <QSqlQuery>

Database::Database()
{
}

// Ferme la base quand l'objet Database est detruit.
Database::~Database()
{
    if (db.isOpen()) {
        db.close();
    }
}

// Ouvre le fichier SQLite.
bool Database::ouvrir(QString chemin)
{
    // QSQLITE = le pilote Qt pour SQLite.
    db = QSqlDatabase::addDatabase("QSQLITE");

    // La base est juste un fichier.
    db.setDatabaseName(chemin);

    if (!db.open()) {
        erreur = db.lastError().text();
        return false;
    }

    return true;
}

// Cree la table Livres si besoin.
bool Database::creerTables()
{
    // QSqlQuery sert a lancer les requetes SQL.
    QSqlQuery query(db);

    if (!query.exec("CREATE TABLE IF NOT EXISTS Livres(Id INTEGER PRIMARY KEY AUTOINCREMENT, Titre TEXT, Auteur TEXT, Disponibilite TEXT);")) {
        erreur = query.lastError().text();
        return false;
    }

    return true;
}

// Ajoute un livre dans la table.
bool Database::ajouterLivre(Livre livre)
{
    QSqlQuery query(db);

    // :titre, :auteur et :disponibilite sont remplis par bindValue().
    query.prepare("INSERT INTO Livres(Titre, Auteur, Disponibilite) VALUES(:titre, :auteur, :disponibilite)");
    query.bindValue(":titre", livre.getTitre());
    query.bindValue(":auteur", livre.getAuteur());
    query.bindValue(":disponibilite", livre.getDisponibiliteTexte());

    if (!query.exec()) {
        erreur = query.lastError().text();
        return false;
    }

    return true;
}

// Supprime un livre avec son id.
bool Database::supprimerLivre(int id)
{
    QSqlQuery query(db);
    query.prepare("DELETE FROM Livres WHERE Id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        erreur = query.lastError().text();
        return false;
    }

    return true;
}

// Renvoie la connexion a la base.
QSqlDatabase Database::getDb()
{
    return db;
}

// Renvoie la derniere erreur.
QString Database::getErreur()
{
    return erreur;
}
