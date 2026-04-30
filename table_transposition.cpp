#include "table_transposition.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <locale>
#include <algorithm>
#include <limits>
#include <codecvt>

using namespace std;

// Чтение файла в UTF-8
static string readFileUTF8(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file " + filename);
    }
    
    string content;
    file.seekg(0, ios::end);
    content.resize(file.tellg());
    file.seekg(0, ios::beg);
    file.read(&content[0], content.size());
    file.close();
    
    return content;
}

// Запись в файл UTF-8
static void writeToFileUTF8(const string& filename, const string& content) {
    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        file.write(content.c_str(), content.size());
        file.close();
    }
}

// Получить длину UTF-8 символа
static size_t getUtf8CharLength(unsigned char first_byte) {
    if (first_byte <= 0x7F) return 1;
    if ((first_byte & 0xE0) == 0xC0) return 2;
    if ((first_byte & 0xF0) == 0xE0) return 3;
    if ((first_byte & 0xF8) == 0xF0) return 4;
    return 1;
}

// Разбить UTF-8 строку на символы
static vector<string> splitUTF8(const string& text) {
    vector<string> chars;
    
    for (size_t i = 0; i < text.length();) {
        unsigned char first_byte = text[i];
        size_t char_len = getUtf8CharLength(first_byte);
        
        if (i + char_len > text.length()) {
            chars.push_back(text.substr(i, 1));
            i++;
        } else {
            chars.push_back(text.substr(i, char_len));
            i += char_len;
        }
    }
    
    return chars;
}

// Удалить пробелы из UTF-8 строки
static string removeSpacesUTF8(const string& text) {
    vector<string> chars = splitUTF8(text);
    string result;
    
    for (const string& ch : chars) {
        if (ch != " " && ch != "\t" && ch != "\n" && ch != "\r") {
            result += ch;
        }
    }
    
    return result;
}

// Подсчет символов в UTF-8 строке
static int countUtf8Chars(const string& text) {
    int count = 0;
    
    for (size_t i = 0; i < text.length();) {
        unsigned char first_byte = text[i];
        size_t char_len = getUtf8CharLength(first_byte);
        
        if (i + char_len > text.length()) {
            i++;
        } else {
            i += char_len;
        }
        count++;
    }
    
    return count;
}


static string encryptTableTranspositionUTF8(const string& text, int rows, int cols, bool isRussian) {

    string cleanText = removeSpacesUTF8(text);
    
    vector<string> cleanChars;
    for (size_t i = 0; i < cleanText.length();) {
        unsigned char first_byte = cleanText[i];
        size_t char_len = getUtf8CharLength(first_byte);
        
        if (i + char_len > cleanText.length()) {
            char_len = 1;
        }
        
        string ch = cleanText.substr(i, char_len);
        cleanChars.push_back(ch);
        i += char_len;
    }
    
    int tableSize = rows * cols;
    if (cleanChars.size() > tableSize) {
        cleanChars.resize(tableSize);
        
        if (isRussian) {
            cout << "Текст обрезан до " << tableSize << " символов" << endl;
        } else {
            cout << "Text truncated to " << tableSize << " characters" << endl;
        }
    }
    
    string fillChar = "_";
    
    vector<vector<string>> table(rows, vector<string>(cols, fillChar));
    
    int index = 0;
    for (int i = 0; i < rows && index < cleanChars.size(); i++) {
        for (int j = 0; j < cols && index < cleanChars.size(); j++) {
            table[i][j] = cleanChars[index++];
        }
    }
    
    string result;
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            result += table[i][j];
        }
    }
    
    return result;
}

static string decryptTableTranspositionUTF8(const string& encrypted, int rows, int cols, bool isRussian) {
    vector<string> chars;
    for (size_t i = 0; i < encrypted.length();) {
        unsigned char first_byte = encrypted[i];
        size_t char_len = getUtf8CharLength(first_byte);
        
        if (i + char_len > encrypted.length()) {
            char_len = 1;
        }
        
        string ch = encrypted.substr(i, char_len);
        chars.push_back(ch);
        i += char_len;
    }
    
    vector<vector<string>> table(rows, vector<string>(cols, "_"));
    
    int index = 0;
    for (int j = 0; j < cols && index < chars.size(); j++) {
        for (int i = 0; i < rows && index < chars.size(); i++) {
            table[i][j] = chars[index++];
        }
    }
    
    string result;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (table[i][j] != "_") {
                result += table[i][j];
            }
        }
    }
    
    return result;
}

static bool selectLanguageCompact() {
    int langChoice;
    while (true) {
        cout << "\nВыберите язык:" << endl;
        cout << "1 — Русский" << endl;
        cout << "2 — Английский" << endl;
        cout << "> ";
        
        if (!(cin >> langChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите 1 или 2" << endl;
            continue;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (langChoice == 1 || langChoice == 2) {
            return (langChoice == 1);
        } else {
            cout << "Неверный выбор!" << endl;
        }
    }
}

void runTableTransposition() {
    cout << "\n[Табличная перестановка]" << endl;
    
    bool isRussian = selectLanguageCompact();
    
    int rows, cols;
    
    if (isRussian) {
        cout << "Строки: ";
    } else {
        cout << "Rows: ";
    }
    cin >> rows;
    
    if (isRussian) {
        cout << "Столбцы: ";
    } else {
        cout << "Columns: ";
    }
    cin >> cols;
    cin.ignore();
    
    if (isRussian) {
        cout << "Файл: ";
    } else {
        cout << "File: ";
    }
    string filename;
    getline(cin, filename);

    string text;
    try {
        text = readFileUTF8(filename);
        
        if (!text.empty() && text.back() == '\n') {
            text.pop_back();
        }
        
        if (isRussian) {
            cout << "\nИсходный текст:" << endl;
        } else {
            cout << "\nOriginal text:" << endl;
        }
        cout << text << endl;
        
    } catch (const exception& e) {
        if (isRussian) {
            cerr << "Ошибка: " << e.what() << endl;
        } else {
            cerr << "Error: " << e.what() << endl;
        }
        return;
    }

    string cleanText = removeSpacesUTF8(text);
    int textLength = countUtf8Chars(cleanText);  
    int tableSize = rows * cols;
    
    if (isRussian) {
        cout << "\nТекст без пробелов (" << textLength << " символов):" << endl;
        cout << cleanText << endl;
        
        if (textLength > tableSize) {
            cout << "⚠ Внимание! Текст длиннее таблицы (" << tableSize << " ячеек)" << endl;
            cout << "Лишние символы будут отброшены" << endl;
        }
    } else {
        cout << "\nText without spaces (" << textLength << " characters):" << endl;
        cout << cleanText << endl;
        
        if (textLength > tableSize) {
            cout << "⚠ Warning! Text is longer than table (" << tableSize << " cells)" << endl;
            cout << "Extra characters will be discarded" << endl;
        }
    }

    string encrypted = encryptTableTranspositionUTF8(text, rows, cols, isRussian);
    string decrypted = decryptTableTranspositionUTF8(encrypted, rows, cols, isRussian);
    
    if (isRussian) {
        cout << "\nЗашифрованный текст:" << endl;
    } else {
        cout << "\nEncrypted text:" << endl;
    }
    cout << encrypted << endl;
    
    if (isRussian) {
        cout << "\nРасшифрованный текст:" << endl;
    } else {
        cout << "\nDecrypted text:" << endl;
    }
    cout << decrypted << endl;
    
    writeToFileUTF8("encrypted_transposition.txt", encrypted);
    writeToFileUTF8("decrypted_transposition.txt", decrypted);
    
    if (isRussian) {
        cout << "\nФайлы сохранены:" << endl;
    } else {
        cout << "\nFiles saved:" << endl;
    }
    cout << "encrypted_transposition.txt" << endl;
    cout << "decrypted_transposition.txt" << endl;
    
    string cleanTextForCompare = cleanText;
    if (textLength > tableSize) {
        // Обрезаем для сравнения
        vector<string> chars;
        for (size_t i = 0; i < cleanText.length();) {
            unsigned char first_byte = cleanText[i];
            size_t char_len = getUtf8CharLength(first_byte);
            
            if (i + char_len > cleanText.length()) {
                char_len = 1;
            }
            
            string ch = cleanText.substr(i, char_len);
            chars.push_back(ch);
            i += char_len;
            
            if (chars.size() >= tableSize) break;
        }
        
        cleanTextForCompare = "";
        for (const string& ch : chars) {
            cleanTextForCompare += ch;
        }
    }
    
    if (decrypted == cleanTextForCompare) {
        if (isRussian) {
            cout << "\n✓ Текст восстановлен корректно" << endl;
        } else {
            cout << "\n✓ Text restored correctly" << endl;
        }
    } else {
        if (isRussian) {
            cout << "\n✗ Текст восстановлен НЕ полностью" << endl;
            cout << "Причина: текст был длиннее таблицы" << endl;
        } else {
            cout << "\n✗ Text not fully restored" << endl;
            cout << "Reason: text was longer than table" << endl;
        }
    }
}