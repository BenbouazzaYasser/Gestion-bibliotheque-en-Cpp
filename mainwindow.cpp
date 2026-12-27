#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDate>
#include <QHeaderView>
#include <QSqlError>
#include <QSqlQuery>

// Constructeur : on prepare la fenetre, les boutons, puis on ouvre la base
// et on cree les tables directement ici (pas de classe Database).
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    // On cree les widgets depuis mainwindow.ui.
    ui->setupUi(this);

    // On relie chaque bouton a sa fonction.
    connect(ui->supprimerLivre, &QPushButton::clicked, this, &MainWindow::onSupprimerLivreClicked);
    connect(ui->Add, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(ui->addAdherent, &QPushButton::clicked, this, &MainWindow::onAddAdherentClicked);
    connect(ui->supprimerAdherent, &QPushButton::clicked, this, &MainWindow::onSupprimerAdherentClicked);
    connect(ui->emprunter, &QPushButton::clicked, this, &MainWindow::onEmprunterClicked);
    connect(ui->retourner, &QPushButton::clicked, this, &MainWindow::onRetournerClicked);

    // La date d'emprunt est pre-remplie avec aujourd'hui (modifiable dans le champ).
    ui->dateEmprunt->setText(QDate::currentDate().toString("yyyy-MM-dd"));

    // --- Ouverture de la base SQLite (fichier livres.db) ---
    db = QSqlDatabase::addDatabase("QSQLITE"); // QSQLITE = le pilote Qt pour SQLite.
    db.setDatabaseName("livres.db");

    if (!db.open()) {
        ui->label->setText("Failed to open database: " + db.lastError().text());
    } else {
        // --- Creation des tables si elles n'existent pas encore ---
        QSqlQuery query(db);
        bool tablesOk = query.exec("CREATE TABLE IF NOT EXISTS Livres(Id INTEGER PRIMARY KEY AUTOINCREMENT, Titre TEXT, Auteur TEXT, Disponibilite TEXT);")
                        && query.exec("CREATE TABLE IF NOT EXISTS Adherents(Id INTEGER PRIMARY KEY AUTOINCREMENT, Nom TEXT, Prenom TEXT, Email TEXT);")
                        // DateRetourPrevue = date de retour prevue a l'emprunt.
                        // DateRetour reste vide tant que le livre n'est pas retourne.
                        && query.exec("CREATE TABLE IF NOT EXISTS Emprunts(Id INTEGER PRIMARY KEY AUTOINCREMENT, IdLivre INTEGER, IdAdherent INTEGER, DateEmprunt TEXT, DateRetourPrevue TEXT, DateRetour TEXT);");

        if (!tablesOk) {
            ui->label->setText("db not created: " + query.lastError().text());
        } else {
            ui->label->setText("db table created");
        }
    }

    // Les modeles gardent les lignes des SELECT.
    modele = new QSqlQueryModel(this);
    modeleAdherents = new QSqlQueryModel(this);
    modeleEmprunts = new QSqlQueryModel(this);
    ui->tableView->setModel(modele);
    ui->tableViewAdherents->setModel(modeleAdherents);
    ui->tableViewEmprunts->setModel(modeleEmprunts);
    rafraichirLivres();
    rafraichirAdherents();
    rafraichirEmprunts();
}

// Destructeur : on ferme la base et on supprime les widgets de Qt Designer.
MainWindow::~MainWindow()
{
    if (db.isOpen()) {
        db.close();
    }
    delete ui;
}

// On lit le formulaire et on ajoute un livre (requete SQL directe).
void MainWindow::onAddClicked()
{
    // trimmed() enleve les espaces avant et apres.
    QString titre = ui->titre->text().trimmed();
    QString auteur = ui->auteur->text().trimmed();

    // Si ni Oui ni Non est selectionne, on stop.
    if (!ui->radioButton->isChecked() && !ui->radioButton_2->isChecked()) {
        ui->label->setText("Choisis une disponibilite (Oui ou Non).");
        return;
    }

    // Oui = dispo, Non = pas dispo.
    bool dispo = ui->radioButton->isChecked();

    // On cree un Livre avec les valeurs du formulaire.
    Livre livre(titre, auteur, dispo);

    // Validation polymorphe : verifier() affiche messageErreur() du Livre si besoin.
    if (!verifier(livre, ui->label)) {
        return;
    }

    // INSERT direct dans la table Livres.
    QSqlQuery query(db);
    query.prepare("INSERT INTO Livres(Titre, Auteur, Disponibilite) VALUES(:titre, :auteur, :disponibilite)");
    query.bindValue(":titre", livre.getTitre());
    query.bindValue(":auteur", livre.getAuteur());
    query.bindValue(":disponibilite", livre.getDisponibiliteTexte());

    if (!query.exec()) {
        ui->label->setText(query.lastError().text());
        return;
    }

    // On rafraichit le tableau et on vide le formulaire.
    rafraichirLivres();
    ui->titre->clear();
    ui->auteur->clear();
    ui->label->setText("Livre ajoute.");
}

// Affiche le message d'erreur de l'element dans le label s'il n'est pas valide.
// Prend un Element& : fonctionne pour Livre, Adherent et Emprunt (polymorphisme).
bool MainWindow::verifier(Element &element, QLabel *label)
{
    if (element.estValide()) {
        return true;
    }

    label->setText(element.messageErreur());
    return false;
}

// On lit l'Id (colonne 0) de la ligne selectionnee.
int MainWindow::getIdSelectionne(QTableView *table)
{
    // currentIndex() = la cellule selectionnee.
    QModelIndex index = table->currentIndex();

    // Pas de ligne selectionnee : on ne fait rien.
    if (!index.isValid()) {
        return -1;
    }

    // Colonne 0 = Id. On reste sur la meme ligne.
    QModelIndex idIndex = index.sibling(index.row(), 0);

    bool ok = false;
    int id = idIndex.data().toInt(&ok);

    // Si ce n'est pas un entier valide, on ne fait rien.
    if (!ok) {
        return -1;
    }

    return id;
}

// Compte les emprunts non retournes pour un livre. -1 si erreur.
int MainWindow::compterEmpruntsLivreEnCours(int id, QString &erreur)
{
    QSqlQuery query(db);
    query.prepare("SELECT COUNT(*) FROM Emprunts WHERE IdLivre = :id AND (DateRetour IS NULL OR DateRetour = '')");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next()) {
        erreur = query.lastError().text();
        return -1;
    }

    return query.value(0).toInt();
}

// Compte les emprunts non retournes pour un adherent. -1 si erreur.
int MainWindow::compterEmpruntsAdherentEnCours(int id, QString &erreur)
{
    QSqlQuery query(db);
    query.prepare("SELECT COUNT(*) FROM Emprunts WHERE IdAdherent = :id AND (DateRetour IS NULL OR DateRetour = '')");
    query.bindValue(":id", id);

    if (!query.exec() || !query.next()) {
        erreur = query.lastError().text();
        return -1;
    }

    return query.value(0).toInt();
}

// On supprime le livre de la ligne selectionnee (sauf s'il est emprunte).
void MainWindow::onSupprimerLivreClicked()
{
    int id = getIdSelectionne(ui->tableView);
    if (id < 0) {
        return;
    }

    // Pas de suppression pendant un emprunt en cours.
    QString erreur;
    int enCours = compterEmpruntsLivreEnCours(id, erreur);
    if (enCours < 0) {
        ui->label->setText(erreur);
        return;
    }
    if (enCours > 0) {
        ui->label->setText("Impossible de supprimer : ce livre est emprunte.");
        return;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM Livres WHERE Id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        ui->label->setText(query.lastError().text());
        return;
    }

    rafraichirLivres();
    ui->label->setText("Livre supprime.");
}

// On lit le formulaire et on ajoute un adherent (requete SQL directe).
void MainWindow::onAddAdherentClicked()
{
    QString nom = ui->nomAdherent->text().trimmed();
    QString prenom = ui->prenomAdherent->text().trimmed();
    QString email = ui->emailAdherent->text().trimmed();

    Adherent adherent(nom, prenom, email);

    if (!verifier(adherent, ui->labelAdherent)) {
        return;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO Adherents(Nom, Prenom, Email) VALUES(:nom, :prenom, :email)");
    query.bindValue(":nom", adherent.getNom());
    query.bindValue(":prenom", adherent.getPrenom());
    query.bindValue(":email", adherent.getEmail());

    if (!query.exec()) {
        ui->labelAdherent->setText(query.lastError().text());
        return;
    }

    rafraichirAdherents();
    ui->nomAdherent->clear();
    ui->prenomAdherent->clear();
    ui->emailAdherent->clear();
    ui->labelAdherent->setText("Adherent ajoute.");
}

// On supprime l'adherent de la ligne selectionnee (sauf s'il a un emprunt en cours).
void MainWindow::onSupprimerAdherentClicked()
{
    int id = getIdSelectionne(ui->tableViewAdherents);
    if (id < 0) {
        return;
    }

    QString erreur;
    int enCours = compterEmpruntsAdherentEnCours(id, erreur);
    if (enCours < 0) {
        ui->labelAdherent->setText(erreur);
        return;
    }
    if (enCours > 0) {
        ui->labelAdherent->setText("Impossible de supprimer : cet adherent a un emprunt en cours.");
        return;
    }

    QSqlQuery query(db);
    query.prepare("DELETE FROM Adherents WHERE Id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        ui->labelAdherent->setText(query.lastError().text());
        return;
    }

    rafraichirAdherents();
    ui->labelAdherent->setText("Adherent supprime.");
}

// On emprunte le livre (date d'aujourd'hui) : sequence de requetes SQL directe.
void MainWindow::onEmprunterClicked()
{
    int idLivre = ui->spinLivre->value();
    int idAdherent = ui->spinAdherent->value();

    // Date d'emprunt : lue dans le champ (pre-rempli avec aujourd'hui). Vide = aujourd'hui.
    QString dateEmp = ui->dateEmprunt->text().trimmed();
    if (dateEmp.isEmpty()) {
        dateEmp = QDate::currentDate().toString("yyyy-MM-dd");
    }
    if (!QDate::fromString(dateEmp, "yyyy-MM-dd").isValid()) {
        ui->labelEmprunt->setText("Date d'emprunt invalide (format yyyy-MM-dd).");
        return;
    }

    Emprunt emprunt(idLivre, idAdherent, dateEmp);

    if (!verifier(emprunt, ui->labelEmprunt)) {
        return;
    }

    // 1) Le livre doit exister et etre disponible.
    QSqlQuery check(db);
    check.prepare("SELECT Disponibilite FROM Livres WHERE Id = :idLivre");
    check.bindValue(":idLivre", idLivre);

    if (!check.exec()) {
        ui->labelEmprunt->setText(check.lastError().text());
        return;
    }
    if (!check.next()) {
        ui->labelEmprunt->setText("Livre introuvable (id " + QString::number(idLivre) + ").");
        return;
    }
    if (check.value(0).toString() != "Oui") {
        ui->labelEmprunt->setText("Ce livre est deja emprunte.");
        return;
    }

    // 2) L'adherent doit exister.
    QSqlQuery checkAdherent(db);
    checkAdherent.prepare("SELECT Id FROM Adherents WHERE Id = :idAdherent");
    checkAdherent.bindValue(":idAdherent", idAdherent);

    if (!checkAdherent.exec()) {
        ui->labelEmprunt->setText(checkAdherent.lastError().text());
        return;
    }
    if (!checkAdherent.next()) {
        ui->labelEmprunt->setText("Adherent introuvable (id " + QString::number(idAdherent) + ").");
        return;
    }

    // Date de retour prevue : lue dans le champ DateRetour. Vide = date du jour.
    QString dateRetPrevue = ui->dateRetour->text().trimmed();
    if (dateRetPrevue.isEmpty()) {
        dateRetPrevue = QDate::currentDate().toString("yyyy-MM-dd");
    }
    if (!QDate::fromString(dateRetPrevue, "yyyy-MM-dd").isValid()) {
        ui->labelEmprunt->setText("Date de retour prevue invalide (format yyyy-MM-dd).");
        return;
    }

    // 3) On insere l'emprunt (DateRetour reste vide tant que le livre n'est pas retourne).
    QSqlQuery query(db);
    query.prepare("INSERT INTO Emprunts(IdLivre, IdAdherent, DateEmprunt, DateRetourPrevue, DateRetour) VALUES(:idLivre, :idAdherent, :dateEmprunt, :dateRetourPrevue, '')");
    query.bindValue(":idLivre", idLivre);
    query.bindValue(":idAdherent", idAdherent);
    query.bindValue(":dateEmprunt", dateEmp);
    query.bindValue(":dateRetourPrevue", dateRetPrevue);

    if (!query.exec()) {
        ui->labelEmprunt->setText(query.lastError().text());
        return;
    }

    // 4) Le livre passe en indisponible.
    QSqlQuery update(db);
    update.prepare("UPDATE Livres SET Disponibilite = 'Non' WHERE Id = :idLivre");
    update.bindValue(":idLivre", idLivre);

    if (!update.exec()) {
        ui->labelEmprunt->setText(update.lastError().text());
        return;
    }

    // Le livre devient indisponible : on rafraichit aussi l'onglet Livres.
    rafraichirEmprunts();
    rafraichirLivres();
    ui->labelEmprunt->setText("Livre emprunte.");
}

// On retourne le livre de l'emprunt selectionne.
void MainWindow::onRetournerClicked()
{
    int id = getIdSelectionne(ui->tableViewEmprunts);
    if (id < 0) {
        ui->labelEmprunt->setText("Selectionne un emprunt dans le tableau.");
        return;
    }

    // 1) On retrouve le livre de cet emprunt et on verifie qu'il n'est pas deja retourne.
    QSqlQuery check(db);
    check.prepare("SELECT IdLivre, DateRetour FROM Emprunts WHERE Id = :id");
    check.bindValue(":id", id);

    if (!check.exec()) {
        ui->labelEmprunt->setText(check.lastError().text());
        return;
    }
    if (!check.next()) {
        ui->labelEmprunt->setText("Emprunt introuvable (id " + QString::number(id) + ").");
        return;
    }
    if (!check.value(1).toString().isEmpty()) {
        ui->labelEmprunt->setText("Cet emprunt est deja retourne.");
        return;
    }

    int idLivre = check.value(0).toInt();

    // 2) Date de retour : toujours la date du jour.
    QString dateRet = QDate::currentDate().toString("yyyy-MM-dd");

    QSqlQuery query(db);
    query.prepare("UPDATE Emprunts SET DateRetour = :dateRetour WHERE Id = :id");
    query.bindValue(":dateRetour", dateRet);
    query.bindValue(":id", id);

    if (!query.exec()) {
        ui->labelEmprunt->setText(query.lastError().text());
        return;
    }

    // 3) Le livre redevient disponible.
    QSqlQuery update(db);
    update.prepare("UPDATE Livres SET Disponibilite = 'Oui' WHERE Id = :idLivre");
    update.bindValue(":idLivre", idLivre);

    if (!update.exec()) {
        ui->labelEmprunt->setText(update.lastError().text());
        return;
    }

    rafraichirEmprunts();
    rafraichirLivres();
    ui->dateRetour->clear();
    ui->labelEmprunt->setText("Livre retourne.");
}

// On lance les SELECT et on met les resultats dans les tableaux.
void MainWindow::rafraichirLivres()
{
    modele->setQuery("SELECT * FROM Livres", db);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::rafraichirAdherents()
{
    modeleAdherents->setQuery("SELECT * FROM Adherents", db);
    ui->tableViewAdherents->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void MainWindow::rafraichirEmprunts()
{
    modeleEmprunts->setQuery("SELECT * FROM Emprunts", db);
    ui->tableViewEmprunts->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}
