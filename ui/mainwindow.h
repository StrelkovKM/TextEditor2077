#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QKeyEvent> 
#include "../include/LlamaWrapper.h"
#include "../include/TText.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // Метод для перехвата нажатий клавиш в редакторе
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void askAI();

private:
    Ui::MainWindow *ui; 
    LlamaWrapper *aiWrapper;
    
    // Экземпляр твоего текста
    TText *coreDocument; 
    
    // Метод для вывода текста из TText на экран
    void renderTextFromCore();
};

#endif // MAINWINDOW_H