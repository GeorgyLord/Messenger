#include "mainwindow.h"
#include "ui_mainwindow.h" // Этот файл CMake сгенерирует сам во время компиляции

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this); // Загружает все кнопки и лейблы из вашего .ui файла

    // Пример обращения к вашему label из .ui:
    // ui->label->setText("Привет из C++!");
}

MainWindow::~MainWindow() {
    delete ui;
}
