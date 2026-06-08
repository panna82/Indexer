#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QCoreApplication>
#include <QDebug>
#include "configreader.h"
#include "database.h"
#include "fileindexer.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    // Читаем конфигурацию
    //ConfigReader::getSettings;
    QString startDir = ConfigReader::getStartDirectory();
    if (startDir.isEmpty()) {
        QMessageBox::information(nullptr, "Ошибка", "Start directory not specified in config.ini");
    }
    else {
    // Подключаемся к базе данных
    ui->textEdit->append("Подключаемся к базе данных.");

    QMessageBox::information(nullptr, "Сообщение", "Подключаемся к базе данных.");

    if (!Database::connect()) {
        QMessageBox::information(nullptr, "Ошибка", "Не удалось подключиться к базе данных.");

    }
    else
    {

    // Создаём таблицы, если их нет
    ui->textEdit->append("Создаём таблицы.");
    QMessageBox::information(nullptr, "Сообщение", "Создаём таблицы.");
    Database::createTables();


    // Начинаем индексацию
    ui->textEdit->append("Начинаем индексацию директории "+startDir);
    QMessageBox::information(nullptr, "Сообщение", "Starting indexing from: "+startDir);
    //qDebug() << "Starting indexing from:" << startDir;
    FileIndexer::indexDirectory(startDir);

    ui->textEdit->append("Индексация завершена");
    QMessageBox::information(nullptr, "Сообщение", "Индексация завершена");
    //qDebug() << "Indexing completed";
}
    }
}

