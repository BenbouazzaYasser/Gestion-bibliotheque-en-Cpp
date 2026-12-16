#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHeaderView>

// Constructeur : on prepare la fenetre, les boutons et la base.
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    // On cree les widgets depuis mainwindow.ui.
    ui->setupUi(this);

    // On relie chaque bouton a sa fonction.
    connect(ui->supprimerLivre, &QPushButton::clicked, this, &MainWindow::onSupprimerLivreClicked);
    connect(ui->tableView, &QTableView::activated, this, &MainWindow::onTableViewActivated);
    connect(ui->Add, &QPushButton::clicked, this, &MainWindow::onAddClicked);

    // On ouvre la base et on cree la table si besoin.
    if (!db.ouvrir()) {
        ui->label->setText("Failed to open database: " + db.getErreur());
    } else if (!db.creerTables()) {
        ui->label->setText("db not created: " + db.getErreur());
    } else {
        ui->label->setText("db table created");
    }

    // Le modele garde les lignes du SELECT.
    modele = new QSqlQueryModel(this);
    ui->tableView->setModel(modele);
    rafraichirLivres();
}

// Destructeur : on supprime les widgets de Qt Designer.
MainWindow::~MainWindow()
{
    delete ui;
}

// On lit le formulaire et on ajoute un livre.
void MainWindow::onAddClicked()
{
    // trimmed() enleve les espaces avant et apres.
    QString titre = ui->titre->text().trimmed();
    QString auteur = ui->auteur->text().trimmed();

    // Si le titre est vide, on stop.
    if (titre.isEmpty()) {
        return;
    }

    // Si l'auteur est vide, on stop.
    if (auteur.isEmpty()) {
        return;
    }

    // Si ni Oui ni Non est selectionne, on stop.
    if (!ui->radioButton->isChecked() && !ui->radioButton_2->isChecked()) {
        return;
    }

    // Oui = dispo, Non = pas dispo.
    bool dispo = ui->radioButton->isChecked();

    // On cree un Livre avec les valeurs du formulaire.
    Livre livre(titre, auteur, dispo);

    if (!livre.estValide()) {
        return;
    }

    // On ajoute le livre avec Database.
    if (!db.ajouterLivre(livre)) {
        ui->label->setText(db.getErreur());
        return;
    }

    // On rafraichit le tableau et on vide le formulaire.
    rafraichirLivres();
    ui->titre->clear();
    ui->auteur->clear();
}

// Relie au tableau, mais pas encore utilise.
void MainWindow::onTableViewActivated(const QModelIndex &index)
{
    (void) index;
}

// On supprime le livre de la ligne selectionnee.
void MainWindow::onSupprimerLivreClicked()
{
    // currentIndex() = la cellule selectionnee.
    QModelIndex index = ui->tableView->currentIndex();

    // Pas de ligne selectionnee : on ne fait rien.
    if (!index.isValid()) {
        return;
    }

    // Colonne 0 = Id. On reste sur la meme ligne.
    QModelIndex idIndex = index.sibling(index.row(), 0);

    bool ok = false;
    int id = idIndex.data().toInt(&ok);

    // Si ce n'est pas un entier valide, on ne fait rien.
    if (!ok) {
        return;
    }

    // On supprime avec Database.
    if (!db.supprimerLivre(id)) {
        ui->label->setText(db.getErreur());
        return;
    }

    // On rafraichit le tableau.
    rafraichirLivres();
}

// On lance SELECT * FROM Livres et on met le resultat dans le tableau.
void MainWindow::rafraichirLivres()
{
    modele->setQuery("SELECT * FROM Livres", db.getDb());

    // On etire les colonnes pour remplir la largeur.
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
