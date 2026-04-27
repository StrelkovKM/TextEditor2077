#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    
    // Задаем глобальный сине-фиолетовый стиль (Cyberpunk/Synthwave)
    QString styleSheet = R"(
        /* Основной фон окна */
        QMainWindow {
            background-color: #0d0914; 
        }

        /* Текстовые редакторы (твой код и лог ИИ) */
        QTextEdit {
            background-color: #151021;
            color: #00f0ff; /* Неоново-синий текст */
            selection-background-color: #b026ff; /* Фиолетовое выделение текста */
            selection-color: #ffffff;
            border: 2px solid #3b2859;
            border-radius: 5px;
            padding: 5px;
            font-family: 'Consolas', 'Courier New', monospace;
            font-size: 14pt;
        }

        /* Фокус на редакторе (когда печатаешь) */
        QTextEdit:focus {
            border: 2px solid #b026ff; /* Подсветка рамки фиолетовым */
        }

        /* Кнопка "Спросить нейронку" */
        QPushButton {
            background-color: #2b1b42;
            color: #00f0ff;
            border: 2px solid #533483;
            border-radius: 6px;
            padding: 8px;
            font-weight: bold;
        }

        /* Анимация наведения на кнопку */
        QPushButton:hover {
            background-color: #533483;
            border: 2px solid #00f0ff;
            color: #ffffff;
        }

        /* Нажатие на кнопку */
        QPushButton:pressed {
            background-color: #b026ff;
        }

        /* Заголовки и текст лейблов */
        QLabel {
            color: #b026ff; /* Неоново-фиолетовый */
            font-size: 12pt;
        }
    )";

    // Применяем стиль ко всему приложению
    a.setStyleSheet(styleSheet);

    // Создаем и показываем главное окно
    // (ИИ теперь загружается внутри конструктора MainWindow)
    MainWindow w;
    w.show();
    
    return a.exec();
}
