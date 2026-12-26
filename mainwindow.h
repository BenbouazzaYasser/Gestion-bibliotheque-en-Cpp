// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QString>
#include <QTableView>
#include <QLabel>

#include "adherent.h"
#include "element.h"
#include "emprunt.h"
#include "livre.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// Fenetre principale : interface + requetes SQL directes (pas de classe Database).
// Seuls Livre/Adherent/Emprunt sont des classes metier OOP.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    // Quand on clique sur Submit (onglet Livres).
    void onAddClicked();

    // Quand on clique sur Supprimer livre.
    void onSupprimerLivreClicked();

    // Quand on clique sur Submit (onglet Adherents).
    void onAddAdherentClicked();

    // Quand on clique sur Supprimer adherent.
    void onSupprimerAdherentClicked();

    // Quand on clique sur Emprunter (onglet Emprunts).
    void onEmprunterClicked();

    // Quand on clique sur Retourner livre.
    void onRetournerClicked();

private:
    // Relit les tables et met a jour les tableaux.
    void rafraichirLivres();
    void rafraichirAdherents();
    void rafraichirEmprunts();

    // Verifie un Element (Livre, Adherent ou Emprunt) et affiche son messageErreur()
    // dans le label s'il n'est pas valide. Renvoie true si l'element est valide.
    bool verifier(Element &element, QLabel *label);

    // Lit l'Id (colonne 0) de la ligne selectionnee dans un tableau. -1 si rien/illisible.
    int getIdSelectionne(QTableView *table);

    // Compte les emprunts en cours (date de retour vide) pour un livre. -1 si erreur.
    int compterEmpruntsLivreEnCours(int id, QString &erreur);

    // Compte les emprunts en cours (date de retour vide) pour un adherent. -1 si erreur.
    int compterEmpruntsAdherentEnCours(int id, QString &erreur);

    Ui::MainWindow *ui;              // Les widgets de Qt Designer.
    QSqlDatabase db;                 // La connexion SQLite (ouverte ici, directement).
    QSqlQueryModel *modele;          // Livres affiches.
    QSqlQueryModel *modeleAdherents; // Adherents affiches.
    QSqlQueryModel *modeleEmprunts;  // Emprunts affiches.
};
