/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab;
    QTableView *tableView;
    QPushButton *Add;
    QLineEdit *titre;
    QLabel *label_2;
    QLineEdit *auteur;
    QLabel *label_3;
    QLabel *label_5;
    QRadioButton *radioButton;
    QRadioButton *radioButton_2;
    QLabel *label;
    QPushButton *supprimerLivre;
    QWidget *tab_2;
    QWidget *tab_3;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(978, 774);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(10, 20, 961, 751));
        tab = new QWidget();
        tab->setObjectName("tab");
        tableView = new QTableView(tab);
        tableView->setObjectName("tableView");
        tableView->setGeometry(QRect(5, 151, 951, 511));
        Add = new QPushButton(tab);
        Add->setObjectName("Add");
        Add->setGeometry(QRect(540, 90, 61, 31));
        Add->setStyleSheet(QString::fromUtf8("color: rgb(255, 255, 255);\n"
"background-color: rgb(0, 85, 0);"));
        titre = new QLineEdit(tab);
        titre->setObjectName("titre");
        titre->setGeometry(QRect(150, 10, 451, 31));
        label_2 = new QLabel(tab);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(50, 10, 63, 20));
        auteur = new QLineEdit(tab);
        auteur->setObjectName("auteur");
        auteur->setGeometry(QRect(150, 50, 451, 31));
        label_3 = new QLabel(tab);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(50, 50, 63, 20));
        label_5 = new QLabel(tab);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(50, 90, 91, 20));
        radioButton = new QRadioButton(tab);
        radioButton->setObjectName("radioButton");
        radioButton->setGeometry(QRect(150, 90, 111, 25));
        radioButton_2 = new QRadioButton(tab);
        radioButton_2->setObjectName("radioButton_2");
        radioButton_2->setGeometry(QRect(210, 90, 111, 25));
        label = new QLabel(tab);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 670, 171, 31));
        supprimerLivre = new QPushButton(tab);
        supprimerLivre->setObjectName("supprimerLivre");
        supprimerLivre->setGeometry(QRect(810, 670, 141, 31));
        supprimerLivre->setStyleSheet(QString::fromUtf8("background-color: rgb(170, 0, 0);\n"
"color: rgb(255, 255, 255);"));
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        tabWidget->addTab(tab_3, QString());
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        Add->setText(QCoreApplication::translate("MainWindow", "Submit", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Titre", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Auteur", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Disponibilite", nullptr));
        radioButton->setText(QCoreApplication::translate("MainWindow", "Oui", nullptr));
        radioButton_2->setText(QCoreApplication::translate("MainWindow", "Non", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "[+]Status", nullptr));
        supprimerLivre->setText(QCoreApplication::translate("MainWindow", "Supprimer livre", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "Livres", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "Adherants", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "Page", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
