#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->searchButton->setEnabled(false);

    connect(ui->loadButton, &QPushButton::clicked, this, &MainWindow::onLoadFile);
    connect(ui->searchButton, &QPushButton::clicked, this, &MainWindow::onStartSearch);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onLoadFile()
{
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть файл графа", QString(), "Text files (*.txt);;All files (*)");

    if (fileName.isEmpty()) return;

    if (ui->graphContainer->loadGraphFromFile(fileName))
    {
        ui->statusLabel->setText(QString("Загружено: %1 вершин, %2 рёбер. Перетаскивайте вершины мышью.")
            .arg(ui->graphContainer->vertexCount())
            .arg(ui->graphContainer->edgeCount()));
        ui->searchButton->setEnabled(true);
    }
    else
    {
        QMessageBox::critical(this, "Ошибка", "Не удалось загрузить файл. Проверьте формат.");
        ui->statusLabel->setText("Ошибка загрузки");
    }
}

void MainWindow::onStartSearch()
{
    bool ok1, ok2;
    int from = ui->startEdit->text().toInt(&ok1);
    int to = ui->endEdit->text().toInt(&ok2);

    if (!ok1 || !ok2)
    {
        QMessageBox::warning(this, "Ошибка", "Введите корректные номера вершин.");
        return;
    }

    QVector<int> path = ui->graphContainer->findShortestPath(from, to);

    if (path.isEmpty())
    {
        ui->statusLabel->setText(QString("Путь от %1 до %2 не найден!").arg(from).arg(to));
        QMessageBox::information(this, "Путь не найден", QString("Между вершинами %1 и %2 нет пути.").arg(from).arg(to));
    }
    else
    {
        ui->graphContainer->startCarAnimation(path);

        ui->statusLabel->setText(QString("Путь: %1 → %2, вершин в пути: %3. Машинка едет...").arg(from).arg(to).arg(path.size()));
    }
}
