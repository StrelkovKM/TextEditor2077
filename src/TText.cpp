#include "TText.h"

TText::TText(const std::string &filepath)
{
    if (filepath.empty()) {
        firstparagraph = nullptr;
        lastparagraph = nullptr;
        return;
    }

    TParagraph* current = firstparagraph;
    FileListHandler input(filepath, ParserTxt());
    input.openToRead();
    while(input.isDone())
    {
        std::vector<std::string_view> paragraphs = input.read();
        for (const auto& p_view : paragraphs)
        {
            TParagraph* newNode = new TParagraph(p_view);

            if (!firstparagraph) {
                firstparagraph = newNode;
                lastparagraph = newNode;
            } else {
                newNode->previous = lastparagraph;
                lastparagraph->next = newNode;
                lastparagraph = newNode;
            }
        }
    }
    input.finalize();
}

TText::~TText()
{
    TParagraph* current = firstparagraph;
    while (current) 
    {
        TParagraph* nextNode = current->next;
        delete current; 
        current = nextNode;
    }
    firstparagraph = nullptr;
    lastparagraph = nullptr;
}

TTextIterator TText::begin() const
{
    TParagraph* currP = firstparagraph;
    while (currP) {
        TWord* currW = currP->firstword;
        while (currW) {
            TLetter* currL = currW->firstletter;
            if (currL) return TTextIterator(currP, currW, currL);
            currW = currW->next;
        }
        currP = currP->next;
    }
    return TTextIterator(nullptr, nullptr, nullptr);
}

void TText::AddChar(char c) {
    // 1. Если текст абсолютно пустой, создаем первый абзац
    if (!firstparagraph) {
        firstparagraph = new TParagraph("");
        lastparagraph = firstparagraph;
    }
    
    // 2. Если нажат Enter, создаем новый абзац и переходим на него
    if (c == '\n') {
        TParagraph* newPara = new TParagraph("");
        newPara->previous = lastparagraph;
        lastparagraph->next = newPara;
        lastparagraph = newPara;
        return;
    }
    
    // 3. Убеждаемся, что в абзаце есть хотя бы одно слово
    if (!lastparagraph->lastword) {
        lastparagraph->firstword = new TWord("");
        lastparagraph->lastword = lastparagraph->firstword;
    }

    // 4. Если нажат пробел, мы завершаем текущее слово и создаем новое
    if (c == ' ') {
        TWord* newWord = new TWord("");
        newWord->previous = lastparagraph->lastword;
        lastparagraph->lastword->next = newWord;
        lastparagraph->lastword = newWord;
        return;
    }

    // 5. Обычные буквы просто добавляем в конец текущего слова
    lastparagraph->lastword->AddLetter(c);
}

void TText::SaveToFile(const std::string& filename) {
    // 1. Собираем текст из дерева в массив строк (каждая строка = абзац)
    std::vector<std::string> lines;
    std::string currentParagraphText = "";

    for (TTextIterator it = begin(); it; ++it) {
        if (it.GetLetter()) {
            currentParagraphText += it.GetLetter()->getLetter();
        }
        
        // Конец слова - добавляем пробел (если это не самое последнее слово абзаца)
        if (it.GetLetter() != nullptr && it.GetLetter()->next == nullptr && it.GetWord()->next != nullptr) {
            currentParagraphText += " ";
        }
        
        // Конец абзаца - пушим собранную строку в вектор и очищаем буфер
        if (it.GetLetter() != nullptr && it.GetLetter()->next == nullptr && it.GetWord()->next == nullptr) {
            lines.push_back(currentParagraphText);
            currentParagraphText.clear();
        }
    }
    
    // Если после обхода остался непустой текст (например, текст не завершался переносом)
    if (!currentParagraphText.empty()) {
        lines.push_back(currentParagraphText);
    }

    // 2. Конвертируем std::string в std::string_view, как того требует IListHandler::bou_t
    // Важно: вектор lines должен существовать все время, пока мы используем boundaries!
    std::vector<std::string_view> boundaries;
    boundaries.reserve(lines.size());
    for (const auto& line : lines) {
        boundaries.emplace_back(line);
    }

    // 3. Вызываем твой хэндлер для записи на диск
    FileListHandler output(filename, ParserTxt());
    try {
        output.openToWrite();
        output.write(boundaries);
        output.finalize(); // Очистка и закрытие
    } catch (const std::exception& e) {
        // В случае проблем с доступом к файлу можно вывести ошибку
        // std::cerr << "Ошибка сохранения: " << e.what() << std::endl;
    }
}

TTextIterator TText::deleteLetter(TTextIterator &letter)
{
    if (!letter) {
        return TTextIterator(nullptr, nullptr, nullptr);
    }

    TParagraph* p = letter.GetParagraph();
    TWord* w = letter.GetWord();
    TLetter* l = letter.GetLetter();

    TTextIterator nextIt = letter;
    ++nextIt;

    if (l->previous) {
        l->previous->next = l->next;
    } else {
        w->firstletter = l->next;
    }

    if (l->next) {
        l->next->previous = l->previous;
    } else {
        w->lastletter = l->previous;
    }

    delete l;

    if (!w->firstletter) {
        if (w->previous) {
            w->previous->next = w->next;
        } else {
            p->firstword = w->next;
        }

        if (w->next) {
            w->next->previous = w->previous;
        } else {
            p->lastword = w->previous;
        }

        delete w;

        if (!p->firstword) {
            if (p->previous) {
                p->previous->next = p->next;
            } else {
                firstparagraph = p->next;
            }

            if (p->next) {
                p->next->previous = p->previous;
            } else {
                lastparagraph = p->previous;
            }

            delete p;
        }
    }

    return nextIt;
}

void TText::LoadFromFile(const std::string &filename)
{
    // В идеале тут должен быть вызов деструктора или метода Clear() для очистки старого дерева
    firstparagraph = nullptr; 
    
    FileListHandler input(filename, ParserTxt());
    try {
        input.openToRead();
        while (!input.isDone()) {
            auto boundaries = input.read();
            for (const auto& line : boundaries) {
                // Добавляем каждую букву строки
                for (char c : line) {
                    AddChar(c);
                }
                // FileListHandler разбивает файл по \n, поэтому возвращаем перенос абзаца
                AddChar('\n'); 
            }
        }
    } catch (const std::exception& e) {
        // Ошибка чтения файла (например, если его нет)
    }
}

void TText::DeleteByteAt(int targetOffset) {
    if (!firstparagraph) return;

    int currentOffset = 0;
    TParagraph* p = firstparagraph;

    while (p) {
        TWord* w = p->firstword;
        while (w) {
            TLetter* l = w->firstletter;
            while (l) {
                // 1. УДАЛЕНИЕ БУКВЫ
                if (currentOffset == targetOffset) {
                    if (l->previous) l->previous->next = l->next;
                    else w->firstletter = l->next;

                    if (l->next) l->next->previous = l->previous;

                    delete l;

                    // Очистка, если слово стало пустым
                    if (!w->firstletter) {
                        if (w->previous) w->previous->next = w->next;
                        else p->firstword = w->next;
                        if (w->next) w->next->previous = w->previous;
                        delete w;
                    }
                    // Очистка, если абзац стал пустым
                    if (!p->firstword) {
                        if (p->previous) p->previous->next = p->next;
                        else firstparagraph = p->next;
                        if (p->next) p->next->previous = p->previous;
                        delete p;
                    }
                    return;
                }
                currentOffset++;
                l = l->next;
            }
            
            // 2. УДАЛЕНИЕ ПРОБЕЛА (Слияние слов)
            if (w->next) {
                if (currentOffset == targetOffset) {
                    TWord* nextWord = w->next;
                    TLetter* lastLetter = w->firstletter;
                    
                    if (lastLetter) {
                        while (lastLetter->next) lastLetter = lastLetter->next;
                        lastLetter->next = nextWord->firstletter;
                        if (nextWord->firstletter) nextWord->firstletter->previous = lastLetter;
                    } else {
                        w->firstletter = nextWord->firstletter;
                    }
                    
                    w->next = nextWord->next;
                    if (nextWord->next) nextWord->next->previous = w;
                    
                    nextWord->firstletter = nullptr; // Чтобы не удалить вложенные буквы
                    delete nextWord;
                    return;
                }
                currentOffset++;
            }
            w = w->next;
        }
        
        // 3. УДАЛЕНИЕ ПЕРЕНОСА СТРОКИ (Слияние абзацев)
        if (p->next) {
            if (currentOffset == targetOffset) {
                TParagraph* nextPara = p->next;
                TWord* lastWord = p->firstword;
                
                if (lastWord) {
                    while (lastWord->next) lastWord = lastWord->next;
                    lastWord->next = nextPara->firstword;
                    if (nextPara->firstword) nextPara->firstword->previous = lastWord;
                } else {
                    p->firstword = nextPara->firstword;
                }
                
                p->next = nextPara->next;
                if (nextPara->next) nextPara->next->previous = p;
                
                nextPara->firstword = nullptr;
                delete nextPara;
                return;
            }
            currentOffset++;
        }
        p = p->next;
    }
}
bool TText::FindWord(const std::string &searchWord) const
{
    TWord* lastCheckedWord = nullptr;

    for (TTextIterator it = begin(); it; ++it) 
    {
        TWord* currentWord = it.GetWord();

        if (currentWord != nullptr && currentWord != lastCheckedWord) 
        {
            if (currentWord->ToString() == searchWord) {
                return true; 
            }
            lastCheckedWord = currentWord;
        }
    }
    
    return false; 
}

std::vector<int> ComputePrefixFunction(const std::string& pattern) {
    int m = pattern.length();
    std::vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

bool TText::FindSubstringKMP(const std::string& searchWord) const 
{
    if (searchWord.empty()) return false;
    
    std::vector<int> pi = ComputePrefixFunction(searchWord);
    int j = 0; 
    
    for (TTextIterator it = begin(); it; ++it) 
    {
        char currentChar = it->getLetter();
        
        while (j > 0 && currentChar != searchWord[j]) {
            j = pi[j - 1];
        }
        
        if (currentChar == searchWord[j]) {
            j++;
        }
        
        if (j == searchWord.length()) {
            return true;
        }
    }
    
    return false;
}
