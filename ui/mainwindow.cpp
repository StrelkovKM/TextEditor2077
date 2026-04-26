#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPushButton>
#include <QTextCursor>

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // Инициализация ИИ (оставляем как было)
    aiWrapper = new LlamaWrapper();
    aiWrapper->loadModel("../models/saiga_gemma3_12b.Q4_K_M.gguf");
    connect(ui->aiButton, &QPushButton::clicked, this, &MainWindow::askAI);

    // Инициализация твоего бэкенда
    coreDocument = new TText(""); // Создаем пустой документ
    
    // Устанавливаем перехватчик событий на текстовое поле
    ui->editor->installEventFilter(this);
}

// Перехватываем нажатия клавиш
bool MainWindow::eventFilter(QObject *obj, QEvent *event) {
    if (obj == ui->editor && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent *>(event);
        
        // Получаем символ, который нажал пользователь
        QString text = keyEvent->text();
        int key = keyEvent->key();

        // 1. Обрабатываем спец. клавиши
        if (key == Qt::Key_Backspace) {
            // Вызов твоего метода удаления
            // coreDocument->ProcessBackspace(); 
        } 
        else if (key == Qt::Key_Return || key == Qt::Key_Enter) {
            // Вызов твоего метода разделения абзаца
            // coreDocument->ProcessEnter(); 
        }
        else if (!text.isEmpty()) {
            // 2. Обычные буквы отправляем в твой класс
            // Временно используем std::string, так как у тебя char
            std::string stdText = text.toStdString();
            if (!stdText.empty()) {
                // Если у тебя еще нет метода вставки в текущую позицию,
                // можешь пока добавлять в конец:
                // currentWord->AddLetter(stdText[0]); 
            }
        }

        // 3. Обновляем экран
        renderTextFromCore();

        // 4. Возвращаем true, чтобы запретить QTextEdit 
        // печатать букву самостоятельно (мы уже сохранили ее в TText)
        return true; 
    }
    
    // Остальные события (клик мышки, скролл) пропускаем как обычно
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::renderTextFromCore() {
    // Эта функция проходит по всему твоему TText с помощью итератора
    // и формирует итоговую строку для вывода на экран
    
    QString screenText = "";
    
    // Пример сборки текста (адаптируй под свой итератор):
    /*
    for (TTextIterator it = coreDocument->begin(); it; ++it) {
        screenText += it.GetLetter()->getLetter();
        // Добавляй пробелы и переносы строк, проверяя it.GetWord() и it.GetParagraph()
    }
    */
    
    // Выводим собранный текст на экран (блокируем сигналы, чтобы не зациклить)
    ui->editor->blockSignals(true);
    ui->editor->setPlainText(screenText);
    
    // Устанавливаем курсор в конец (для начала так проще)
    QTextCursor cursor = ui->editor->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->editor->setTextCursor(cursor);
    
    ui->editor->blockSignals(false);
}

void MainWindow::askAI() {
    // Оставляем логику ИИ без изменений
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
    if (aiWrapper) delete aiWrapper;
    if (coreDocument) delete coreDocument;
}