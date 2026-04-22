#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    aiWrapper = new LlamaWrapper();
    aiWrapper->loadModel("../models/saiga_gemma3_12b.Q4_K_M.gguf");

    connect(ui->aiButton, &QPushButton::clicked, this, &MainWindow::askAI);
}

void MainWindow::askAI() {
    QString userText = ui->editor->toPlainText();
    
    if (userText.isEmpty()) {
        ui->aiLog->append("<b>System:</b> Пожалуйста, напишите что-нибудь в редакторе.");
        return;
    }

    ui->aiLog->append("<b>Вы:</b> " + userText);
    ui->aiLog->append("<i>[Gemma 3 генерирует ответ...]</i>");

    std::string response = aiWrapper->generateResponse(userText.toStdString());
    
    ui->aiLog->append("<b>AI:</b> " + QString::fromStdString(response));
}

MainWindow::~MainWindow() {
    delete ui; 
    
    if (aiWrapper) {
        delete aiWrapper;
    }
}