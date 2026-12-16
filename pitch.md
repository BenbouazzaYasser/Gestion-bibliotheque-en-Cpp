# Pitch du projet - Gestion de livres

## Pitch rapide (2 minutes)

Bonjour, mon projet est une application desktop de gestion de livres en C++ avec Qt et SQLite.

Le point de depart est `main.cpp`. Il cree l'application Qt avec `QApplication`, puis la fenetre principale avec `MainWindow w;`. Ensuite, `w.show()` affiche la fenetre et `QApplication::exec()` lance la boucle des evenements. La fenetre est donc creee avant `show()` : `show()` sert seulement a l'afficher.

La classe `MainWindow` represente la fenetre. Elle possede un membre `Database db`, donc la connexion a la base de donnees vit aussi longtemps que la fenetre. Dans le constructeur, on prepare les widgets avec `ui->setupUi(this)`, on relie les boutons aux fonctions avec `connect()`, puis on ouvre la base et on cree la table `Livres` si elle n'existe pas.

La classe `Livre` represente un livre. Ses attributs sont prives : `idLivre`, `titreLivre`, `auteurLivre` et `disponible`. On y accede avec des getters et des setters. La methode `estValide()` verifie que le titre et l'auteur ne sont pas vides. La methode `getDisponibiliteTexte()` transforme le booleen en `"Oui"` ou `"Non"` pour le tableau et la base.

La classe `Database` gere la connexion SQLite et les requetes. Elle a une methode `ouvrir()` pour ouvrir le fichier `livres.db`, `creerTables()` pour creer la table, `ajouterLivre()` pour inserer un livre et `supprimerLivre()` pour supprimer un livre avec son id. Les requetes utilisent `prepare()` et `bindValue()` pour remplir les parametres. Si une requete echoue, le message d'erreur est garde dans `erreur` et affiche dans le label de la fenetre.

Quand on clique sur Submit, on lit le titre et l'auteur, on verifie qu'ils ne sont pas vides, on verifie qu'une disponibilite est choisie, puis on cree un objet `Livre`. Ensuite, on appelle `db.ajouterLivre(livre)`, on rafraichit le tableau et on vide le formulaire.

Pour afficher les livres, `MainWindow` utilise un `QSqlQueryModel` avec la requete `SELECT * FROM Livres`. Le modele est relie au `QTableView` avec `ui->tableView->setModel(modele)`.

Pour supprimer un livre, on prend la cellule selectionnee avec `currentIndex()`. On lit l'Id dans la colonne 0 avec `sibling(index.row(), 0)`. On convertit la valeur en entier, puis on appelle `db.supprimerLivre(id)`. Apres la suppression, on rafraichit le tableau.

J'ai separe le projet en trois parties : l'interface avec `MainWindow`, les donnees avec `Livre`, et la base de donnees avec `Database`. Cela rend le code plus lisible et plus facile a modifier.

## Ce que je montre pendant la demo

1. Lancer l'application.
2. Montrer que la base est ouverte et que la table existe.
3. Ajouter un livre avec un titre, un auteur et une disponibilite.
4. Montrer le livre dans le tableau.
5. Cliquer sur une autre colonne que l'Id, puis supprimer le livre.
6. Montrer que la ligne disparait.
7. Ouvrir `livre.h`, `database.h` et `mainwindow.h` pour expliquer les classes.

## Questions probables

### Pourquoi `Database` est un membre de `MainWindow` ?

Parce que la connexion doit rester ouverte pendant toute la duree de vie de la fenetre. Si `Database` etait une variable locale dans le constructeur, elle serait detruite a la fin du constructeur et les boutons n'auraient plus acces a la base.

### Pourquoi utiliser une classe `Livre` au lieu de passer des `QString` ?

Pour regrouper les donnees d'un livre dans un seul objet, cacher les attributs avec `private`, et mettre la validation dans `estValide()`. C'est de l'encapsulation.

### Pourquoi `QSqlQueryModel` ?

Parce que le tableau doit seulement afficher le resultat d'un `SELECT`. `QSqlQueryModel` fait ce travail directement. Pour un projet plus grand, on pourrait creer un modele personnalise avec une liste d'objets `Livre`, mais ce n'est pas necessaire ici.

### Comment la suppression sait quel livre supprimer ?

`currentIndex()` donne la cellule selectionnee. `sibling(index.row(), 0)` prend la meme ligne mais la colonne 0, qui est l'Id. Cet Id est envoye dans `DELETE FROM Livres WHERE Id = :id`.

### A quoi sert `connect()` ?

`connect()` relie un signal a un slot. Par exemple, le signal `clicked` du bouton Submit appelle la fonction `onAddClicked()`. C'est le systeme de signal/slot de Qt.

### Pourquoi `prepare()` et `bindValue()` ?

Pour separer la requete SQL des valeurs saisies. Les valeurs ne sont pas collees directement dans la chaine SQL, ce qui evite les problemes avec les apostrophes et les injections SQL.

### Pourquoi SQLite ?

Parce que c'est une base de donnees dans un simple fichier. Il n'y a pas de serveur a installer, ce qui est pratique pour une application desktop.

### Quels concepts OOP sont utilises ?

- Encapsulation : les attributs de `Livre` sont prives.
- Abstraction : `Database` cache les details de la connexion et des requetes.
- Composition : `MainWindow` contient un objet `Database`.
- Separation des responsabilites : l'interface, les donnees et la base sont dans des classes differentes.

### Pourquoi `#pragma once` ?

Pour eviter qu'un fichier d'en-tete soit inclus plusieurs fois dans la meme compilation. Sans cela, on peut avoir des erreurs de redefinition.

## Limites du projet

- Il n'y a pas encore de modification d'un livre.
- Les onglets Adherants et Emprunts ne sont pas encore implementes.
- Le tableau lit directement la base avec `QSqlQueryModel`, donc il ne cree pas un objet `Livre` pour chaque ligne.

Si le professeur demande ces points, il faut repondre honnetement : ce sont les prochaines etapes. Il vaut mieux dire ce qui est fait et ce qui reste que de pretendre que tout est termine.

## Resume a retenir

- `main.cpp` cree l'application et la fenetre.
- `MainWindow` gere l'interface et possede `Database`.
- `Livre` represente les donnees d'un livre.
- `Database` gere SQLite et les requetes.
- `QSqlQueryModel` affiche le resultat du `SELECT`.
- La suppression utilise l'Id de la ligne selectionnee.
- Le projet separe l'interface, les donnees et la base.
