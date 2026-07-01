#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <mymodelcontact.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    model1 = new MyModelContact(this);
    model2 = new MyModelContact(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton1_clicked()
{
    model1->loadFromFile1("contactList.txt");
}

void MainWindow::on_pushButton3_clicked()
{
    ui->tableView->setModel(model1);
}

void MainWindow::on_pushButton2_clicked()
{
    model2->loadFromFile2("contactList2.txt");
}

void MainWindow::on_pushButton4_clicked()
{
    ui->tableView->setModel(model2);
};
