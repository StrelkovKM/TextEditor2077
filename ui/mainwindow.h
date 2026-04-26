#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "LlamaWrapper.h"
#include "TText.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void askAI();
    void openFile();
    void saveFile();
    void showSearchDialog(); 
    void findNext();

private:
    Ui::MainWindow *ui; 
    LlamaWrapper *aiWrapper;
    TText *coreDocument; 
    
    QString lastSearchText;
    
    void renderTextFromCore(int cursorPosition = -1);
};

#endif // MAINWINDOW_H