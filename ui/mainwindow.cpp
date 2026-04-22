#include "mainwindow.h"
#include "./ui_mainwindow.h" // Этот файл генерируется автоматически из .ui
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

// Функцию main лучше оставить здесь, раз у тебя такая структура в CMake
int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}