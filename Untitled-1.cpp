#include <iostream>
#include <string>
#include <algorithm>
#include <cstring> // для strcpy в стиле C
#include <conio.h> // для _getch()
#include <windows.h> // для SetConsoleCP

using namespace std;

class Word {
private:
    char word[100];               // Слово
    int pageNumbers[10];          // Номера страниц (максимум 10)
    int pageCount;                // Фактическое количество страниц

public:
    // 1. Конструктор по умолчанию
    Word() {
        strcpy(word, "");
        pageCount = 0;
        for (int i = 0; i < 10; i++) {
            pageNumbers[i] = 0;
        }
    }

    // 2. Конструктор с параметрами
    Word(const char* w, int pages[], int count) {
        strcpy(word, w);
        
        // Проверяем, чтобы не превысить 10 страниц
        pageCount = (count > 10) ? 10 : count;
        
        // Копируем номера страниц
        for (int i = 0; i < pageCount; i++) {
            pageNumbers[i] = pages[i];
        }
        
        // Остальные обнуляем
        for (int i = pageCount; i < 10; i++) {
            pageNumbers[i] = 0;
        }
    }

    // 3. Конструктор копирования
    Word(const Word& other) {
        strcpy(word, other.word);
        pageCount = other.pageCount;
        
        for (int i = 0; i < 10; i++) {
            pageNumbers[i] = other.pageNumbers[i];
        }
    }

    // 4. Деструктор
    ~Word() {
        // В данном случае деструктор пустой, так как нет динамической памяти
    }

    // Set-методы
    void setWord(const char* w) {
        strcpy(word, w);
    }

    void setPageNumbers(int pages[], int count) {
        pageCount = (count > 10) ? 10 : count;
        for (int i = 0; i < pageCount; i++) {
            pageNumbers[i] = pages[i];
        }
        for (int i = pageCount; i < 10; i++) {
            pageNumbers[i] = 0;
        }
    }

    void setPageCount(int count) {
        pageCount = (count > 10) ? 10 : count;
    }

    // Get-методы
    const char* getWord() const {
        return word;
    }

    const int* getPageNumbers() const {
        return pageNumbers;
    }

    int getPageCount() const {
        return pageCount;
    }

    // Метод для вывода информации о слове
    void print() const {
        cout << "Слово: " << word << endl;
        cout << "Встречается на " << pageCount << " страницах: ";
        
        if (pageCount == 0) {
            cout << "нет страниц";
        } else {
            for (int i = 0; i < pageCount; i++) {
                cout << pageNumbers[i];
                if (i < pageCount - 1) {
                    cout << ", ";
                }
            }
        }
        cout << endl;
    }

    // Метод для ввода данных
    void input() {
        cout << "Введите слово: ";
        cin >> word;
        
        cout << "Сколько страниц? (не более 10): ";
        cin >> pageCount;
        
        if (pageCount > 10) {
            pageCount = 10;
            cout << "Установлено максимальное количество: 10 страниц" << endl;
        }
        
        if (pageCount > 0) {
            cout << "Введите номера страниц:" << endl;
            for (int i = 0; i < pageCount; i++) {
                cout << "Страница " << (i + 1) << ": ";
                cin >> pageNumbers[i];
            }
        }
        cout << endl;
    }
};

// Функция для вывода слов, встречающихся более чем на N страницах
void printWordsOnMoreThanNPages(Word words[], int size, int N) {
    cout << "\n=== Слова, встречающиеся более чем на " << N << " страницах ===" << endl;
    bool found = false;
    
    for (int i = 0; i < size; i++) {
        if (words[i].getPageCount() > N) {
            cout << "- " << words[i].getWord() << " (" 
                 << words[i].getPageCount() << " страниц)" << endl;
            found = true;
        }
    }
    
    if (!found) {
        cout << "Таких слов не найдено." << endl;
    }
}

// Функция для вывода слов в алфавитном порядке
void printWordsInAlphabeticalOrder(Word words[], int size) {
    cout << "\n=== Слова в алфавитном порядке ===" << endl;
    
    // Создаем временный массив для сортировки
    Word* temp = new Word[size];
    for (int i = 0; i < size; i++) {
        temp[i] = words[i];
    }
    
    // Пузырьковая сортировка по алфавиту
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(temp[j].getWord(), temp[j + 1].getWord()) > 0) {
                // Меняем местами
                Word swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }
    
    // Выводим отсортированный список
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << temp[i].getWord() << endl;
    }
    
    delete[] temp;
}

int main() {
    // Настройка консоли для русского языка
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    // Создаем массив объектов Word
    const int ARRAY_SIZE = 5;
    Word dictionary[ARRAY_SIZE];
    
    // Предварительные данные для инициализации
    int pages1[] = {1, 3, 5, 7};
    int pages2[] = {2, 4, 6};
    int pages3[] = {1, 10};
    int pages4[] = {3, 4, 5, 6, 7, 8};
    int pages5[] = {9};
    
    // Инициализируем объекты с помощью конструкторов
    dictionary[0] = Word("программа", pages1, 4);
    dictionary[1] = Word("алгоритм", pages2, 3);
    dictionary[2] = Word("класс", pages3, 2);
    dictionary[3] = Word("объект", pages4, 6);
    dictionary[4] = Word("метод", pages5, 1);
    
    cout << "=== Исходные данные ===" << endl;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        dictionary[i].print();
    }
    
    // а) Слова, встречающиеся более чем на 2 страницах
    printWordsOnMoreThanNPages(dictionary, ARRAY_SIZE, 2);
    
    // б) Слова в алфавитном порядке
    printWordsInAlphabeticalOrder(dictionary, ARRAY_SIZE);
    
    // Демонстрация работы Set/Get методов
    cout << "\n=== Демонстрация Set/Get методов ===" << endl;
    Word demoWord;
    
    // Устанавливаем значения через Set-методы
    demoWord.setWord("пример");
    int newPages[] = {2, 5, 8};
    demoWord.setPageNumbers(newPages, 3);
    
    // Получаем значения через Get-методы
    cout << "Слово: " << demoWord.getWord() << endl;
    cout << "Количество страниц: " << demoWord.getPageCount() << endl;
    
    const int* pages = demoWord.getPageNumbers();
    cout << "Страницы: ";
    for (int i = 0; i < demoWord.getPageCount(); i++) {
        cout << pages[i] << " ";
    }
    cout << endl;
    
    // Демонстрация конструктора копирования
    cout << "\n=== Демонстрация конструктора копирования ===" << endl;
    Word copiedWord = dictionary[0];
    cout << "Оригинал: ";
    dictionary[0].print();
    cout << "Копия: ";
    copiedWord.print();
    
    _getch();
    return 0;
}