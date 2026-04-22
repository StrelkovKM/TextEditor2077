#include "mainwindow.h"
#include "LlamaWrapper.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    
    LlamaWrapper ai;
    ai.loadModel("../models/saiga_gemma3_12b.Q4_K_M.gguf");

    MainWindow w;
    
    w.show();
    return a.exec();
}
