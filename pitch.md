# Pitch du projet - Gestion de livres (version SQLite)

## Pitch rapide (2 minutes)

Bonjour, mon projet est une application desktop de gestion de livres en C++ avec Qt et SQLite. Elle a trois onglets : Livres, Adherents et Emprunts.

Le point de depart est `main.cpp`. Il cree l'application Qt avec `QApplication`, puis la fenetre principale avec `MainWindow w;`. Ensuite, `w.show()` affiche la fenetre et `QApplication::exec()` lance la boucle des evenements.

La classe `MainWindow` represente la fenetre et fait tout le travail : l'interface, les boutons, et les requetes SQL. Il n'y a pas de classe intermediaire pour la base de donnees : la connexion `QSqlDatabase db` est un membre de `MainWindow`, ouverte dans le constructeur, qui cree aussi les tables `Livres`, `Adherents` et `Emprunts` si elles n'existent pas. C'est un choix volontaire de simplicite.

La classe abstraite `Element` (dans `element.h`) est la base commune : elle declare deux methodes virtuelles pures, `estValide()` et `messageErreur()`. `Livre`, `Adherent` et `Emprunt` en heritent (`class Livre : public Element`) et redefinissent ces deux methodes (`override`).

La classe `Livre` represente un livre : `idLivre`, `titreLivre`, `auteurLivre` et `disponible`, tous prives, avec getters/setters. `estValide()` verifie que le titre et l'auteur ne sont pas vides, et `messageErreur()` renvoie le texte d'erreur correspondant. `Adherent` suit exactement le meme modele (`id`, `nom`, `prenom`, `email`), et `Emprunt` contient `idLivre`, `idAdherent`, `dateEmprunt` et `dateRetour` (vide tant que le livre n'est pas retourne), avec en plus `estEnCours()`.

Cote `MainWindow`, `verifier(Element&, QLabel*)` prend n'importe quel `Element` par reference : si `estValide()` est false, elle affiche `messageErreur()` dans le label. Les slots `onAddClicked()`, `onAddAdherentClicked()` et `onEmprunterClicked()` l'appellent avec un `Livre`, un `Adherent` ou un `Emprunt` : c'est le polymorphisme.

Chaque bouton lance sa requete directement dans son slot avec `QSqlQuery`, `prepare()` et `bindValue()`. Chaque onglet affiche sa table avec un `QSqlQueryModel` relie a un `QTableView`.

## Le flux d'un emprunt

1. L'utilisateur choisit un livre disponible et un adherent dans l'onglet Emprunts (la date d'emprunt est celle d'aujourd'hui, automatiquement).
2. Le slot `onEmprunterClicked()` verifie que le livre existe et est disponible, et que l'adherent existe. Si tout est bon, il insere l'emprunt puis passe le livre en `Non` avec un `UPDATE`.
3. Quand le livre revient, on selectionne l'emprunt et on clique sur Retourner : le slot remplit la date de retour avec aujourd'hui et repasse le livre en `Oui`.

Regles de protection : impossible d'emprunter un livre deja emprunte, et impossible de supprimer un livre ou un adherent qui a un emprunt en cours. Le message d'erreur s'affiche dans le label de l'onglet.

## Ce que je montre pendant la demo

1. Lancer l'application, montrer les trois tables creees.
2. Onglet Livres : ajouter un livre, le voir dans le tableau.
3. Onglet Adherents : ajouter un adherent.
4. Onglet Emprunts : emprunter le livre, montrer qu'il passe en `Non` dans l'onglet Livres.
5. Essayer de le supprimer pendant l'emprunt : refuse. Le retourner, puis supprimer.
6. Ouvrir `livre.h`, `adherent.h`, `emprunt.h` et `mainwindow.h/.cpp` pour expliquer les classes et les requetes dans les slots.

## Questions probables

### Pourquoi la connexion est un membre de `MainWindow` ?
Parce qu'elle doit rester ouverte pendant toute la duree de vie de la fenetre. Si elle etait une variable locale dans le constructeur, elle serait fermee a la fin du constructeur et les boutons ne pourraient plus l'utiliser.

### Pourquoi pas une classe `Database` separee ?
Pour garder le projet simple : les requetes sont dans les slots de `MainWindow`, donc tout le code est au meme endroit. La contrepartie, a dire honnetement : `MainWindow` melange interface et acces aux donnees, donc ce code n'est pas reutilisable tel quel dans un autre projet. Les classes metier `Livre`/`Adherent`/`Emprunt`, elles, restent separees et reutilisables.

### Pourquoi des classes `Livre`, `Adherent`, `Emprunt` ?
Pour regrouper les donnees dans un seul objet, cacher les attributs avec `private`, et mettre la validation dans `estValide()`. C'est de l'encapsulation, et le meme modele est repete pour les trois entites, ce qui rend le code coherent.

### Comment la suppression sait quel enregistrement supprimer ?
`getIdSelectionne()` lit la cellule selectionnee avec `currentIndex()`, prend la colonne 0 (l'Id) avec `sibling(index.row(), 0)`, et cet Id est envoye dans le `DELETE`.

### Comment l'emprunt empeche les doublons ?
Le slot relit la disponibilite du livre avant l'insertion. Si elle n'est pas `Oui`, l'emprunt est refuse avec un message. Apres l'insertion, la disponibilite passe a `Non`, donc un deuxieme emprunt est refuse aussi. Le retour refait l'inverse.

### Pourquoi pas de cles etrangeres dans SQLite ?
SQLite ne les active pas par defaut (`PRAGMA foreign_keys`). Ici, les controles sont faits dans les slots (existence du livre/adherent, emprunt en cours) : c'est visible dans le code et suffisant pour une application mono-utilisateur.

### Pourquoi SQLite ?
C'est une base de donnees dans un simple fichier, sans serveur a installer : pratique pour une application desktop.

### Quels concepts OOP sont utilises ?
- Encapsulation : attributs prives dans `Livre`, `Adherent`, `Emprunt`, validation dans `estValide()`.
- Abstraction et heritage : `Element` est abstraite (`estValide()` et `messageErreur()` virtuelles pures), et `Livre`, `Adherent`, `Emprunt` en heritent.
- Polymorphisme : `MainWindow::verifier(Element&, QLabel*)` traite les trois classes de la meme facon via `Element&`.
- Heritage : `MainWindow` herite de `QMainWindow` et redefinit ses slots.
- Composition : `MainWindow` contient la connexion `QSqlDatabase` et les modeles des tableaux.
- Le choix est assume : pas de classe d'abstraction pour la base, pour garder le code simple et lisible en un seul fichier (`mainwindow.cpp`).

## Limites du projet

- `MainWindow` fait a la fois l'interface et les requetes SQL : pas de reutilisation ni de test de la logique sans ouvrir la fenetre (c'est le prix de la simplicite).
- Pas de modification d'un livre/adherent apres creation (ajout et suppression seulement).
- Dans l'onglet Emprunts, le livre et l'adherent sont choisis par leurs Ids (spinboxes).
- Les dates s'ecrivent au format `yyyy-MM-dd` : `DateEmprunt` est pre-remplie avec aujourd'hui mais modifiable, `DateRetour` (champ du formulaire) sert de date de retour prevue a l'emprunt, et la date de retour effective est toujours la date du jour quand on clique sur Retourner.
- Le tableau lit la base avec `QSqlQueryModel`, donc il ne cree pas un objet `Livre`/`Adherent`/`Emprunt` pour chaque ligne a l'affichage.

## Resume a retenir

- `main.cpp` cree l'application et la fenetre.
- `MainWindow` gere l'interface et parle directement a SQLite (membre `QSqlDatabase db`).
- `Livre`, `Adherent`, `Emprunt` representent les donnees, avec encapsulation.
- Un emprunt passe le livre en `Non`, un retour le repasse en `Oui`.
- La suppression utilise l'Id de la ligne selectionnee.
