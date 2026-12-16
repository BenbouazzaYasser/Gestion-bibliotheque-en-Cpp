// #pragma once evite d'inclure ce fichier plusieurs fois dans la meme compilation.
#pragma once

#include <QMainWindow>
#include <QSqlQueryModel>

#include "database.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// Fenetre principale : fait le lien entre les widgets, Livre et Database.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    // Quand on clique sur Submit.
    void onAddClicked();

    // Quand on active une ligne du tableau.
    void onTableViewActivated(const QModelIndex &index);

    // Quand on clique sur Supprimer livre.
    void onSupprimerLivreClicked();

private:
    // Relit la table et met a jour le tableau.
    void rafraichirLivres();

    Ui::MainWindow *ui;       // Les widgets de Qt Designer.
    Database db;              // La connexion et les requetes.
    QSqlQueryModel *modele;   // Les donnees affichees dans le tableau.
};
