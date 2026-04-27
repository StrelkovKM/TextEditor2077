#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>  
#include <QTextCursor>
#include <QFileDialog>  
#include <QInputDialog> 
#include <QShortcut>    
#include <QMessageBox> 
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    aiWrapper = nullptr; // ИИ пока отключен

    coreDocument = new TText(""); 
    ui->editor->installEventFilter(this);
    connect(ui->aiButton, &QPushButton::clicked, this, &MainWindow::askAI);

    // --- КНОПКИ ФАЙЛОВ ---
    QPushButton *openBtn = new QPushButton("Открыть файл", this);
    ui->aiPanel->insertWidget(0, openBtn);
    connect(openBtn, &QPushButton::clicked, this, &MainWindow::openFile);

    QPushButton *saveBtn = new QPushButton("Сохранить файл", this);
    ui->aiPanel->insertWidget(1, saveBtn);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::saveFile);

    // --- ГОРЯЧИЕ КЛАВИШИ ---
    QShortcut *searchShortcut = new QShortcut(QKeySequence("Ctrl+F"), this);
    connect(searchShortcut, &QShortcut::activated, this, &MainWindow::showSearchDialog);

    QShortcut *saveShortcut = new QShortcut(QKeySequence("Ctrl+S"), this);
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::saveFile);

    // Клавиша F3 для перемещения по поиску
    QShortcut *findNextShortcut = new QShortcut(QKeySequence("F3"), this);
    connect(findNextShortcut, &QShortcut::activated, this, &MainWindow::findNext);
}

void MainWindow::saveFile() {
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить файл", "", "Text Files (*.txt);;All Files (*)");
    if (!fileName.isEmpty()) {
        coreDocument->SaveToFile(fileName.toStdString());
        QMessageBox::information(this, "Успех", "Текст успешно сохранен!");
    }
}

void MainWindow::openFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "Открыть текстовый файл", "", "Text Files (*.txt);;All Files (*)");
    if (!fileName.isEmpty()) {
        if (coreDocument) delete coreDocument;
        
        // Создаем пустой документ
        coreDocument = new TText(""); 
        
        // Загружаем в него файл через новый безопасный метод
        coreDocument->LoadFromFile(fileName.toStdString()); 
        
        renderTextFromCore();
    }
}
// === ЛОГИКА ПОИСКА (Ctrl+F и F3) ===
void MainWindow::showSearchDialog() {
    bool ok;
    QString text = QInputDialog::getText(this, "Поиск", "Введите текст (Далее перемещайтесь по F3):", QLineEdit::Normal, lastSearchText, &ok);
    
    if (ok && !text.isEmpty()) {
        lastSearchText = text;
        ui->editor->moveCursor(QTextCursor::Start);
        findNext(); 
    }
}

void MainWindow::findNext() {
    if (lastSearchText.isEmpty()) return;
    
    bool found = ui->editor->find(lastSearchText);
    
    if (found) {
        QPalette p = ui->editor->palette();
        p.setColor(QPalette::Highlight, QColor("#b026ff"));
        ui->editor->setPalette(p);
    } else {
        ui->editor->moveCursor(QTextCursor::Start);
        if (ui->editor->find(lastSearchText)) {
            QPalette p = ui->editor->palette();
            p.setColor(QPalette::Highlight, QColor("#b026ff"));
            ui->editor->setPalette(p);
        } else {
            QMessageBox::information(this, "Поиск", "Совпадений не найдено.");
        }
    }
}

// === ОБРАБОТКА ВВОДА С КЛАВИАТУРЫ (ПОДДЕРЖКА РУССКОГО) ===
bool MainWindow::eventFilter(QObject *obj, QEvent *event) {
    if (obj == ui->editor && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        QString text = keyEvent->text();
        int key = keyEvent->key();

        if (text.isEmpty() || key == Qt::Key_Control || key == Qt::Key_Shift) {
            return false; 
        }

        if (key == Qt::Key_Backspace) {
            QTextCursor cursor = ui->editor->textCursor();
            if (cursor.hasSelection()) return true; // Выделение пока игнорируем
            
            int visualPos = cursor.position();
            if (visualPos > 0) {
                QString text = ui->editor->toPlainText();
                QString leftText = text.left(visualPos);
                QString charToDelete = leftText.right(1); // Забираем 1 визуальный символ (букву)
                
                // Qt сам скажет нам, 1 или 2 байта весит эта буква
                int bytesToDelete = charToDelete.toUtf8().size();
                int byteOffset = leftText.toUtf8().size() - bytesToDelete;

                // Удаляем байты из нашего связного списка (остальные сами сдвинутся влево)
                for (int i = 0; i < bytesToDelete; ++i) {
                    coreDocument->DeleteByteAt(byteOffset);
                }

                // Перерисовываем экран и оставляем курсор на месте удаления
                renderTextFromCore(visualPos - 1); 
            }
            return true; 
        } 
        else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            coreDocument->AddChar('\n'); 
        }
        else {
            // ФИКС ДЛЯ РУССКОГО ЯЗЫКА: 
            // Мы пробегаемся по всем байтам UTF-8 символа
            std::string stdText = text.toStdString();
            for (char c : stdText) {
                coreDocument->AddChar(c); 
            }
        }

        renderTextFromCore();
        return true; 
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::renderTextFromCore(int cursorPosition) {
    std::string rawScreenText = "";
    for (TTextIterator it = coreDocument->begin(); it; ++it) {
        if (it.GetLetter()) rawScreenText += it.GetLetter()->getLetter();
        if (it.GetLetter() && it.GetLetter()->next == nullptr) rawScreenText += " ";
        if (it.GetLetter() && it.GetLetter()->next == nullptr && it.GetWord()->next == nullptr) rawScreenText += "\n";
    }
    
    ui->editor->blockSignals(true);
    ui->editor->setPlainText(QString::fromStdString(rawScreenText));
    
    QTextCursor cursor = ui->editor->textCursor();
    if (cursorPosition == -1) {
        cursor.movePosition(QTextCursor::End);
    } else {
        // Ставим курсор туда, где он был
        int maxPos = ui->editor->toPlainText().length();
        cursor.setPosition(std::min(cursorPosition, maxPos));
    }
    ui->editor->setTextCursor(cursor);
    
    ui->editor->blockSignals(false);
}

void MainWindow::askAI() {
    // ... логика ИИ остается без изменений ...
}

MainWindow::~MainWindow() {
    delete ui; 
    if (aiWrapper) delete aiWrapper;
    if (coreDocument) delete coreDocument;
}