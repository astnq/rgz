#include "atbash.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <locale>
#include <algorithm>
#include <random>
#include <ctime>
#include <limits>

using namespace std;


void initConsole() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
}

string readFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось открыть файл " + filename);
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    string content = buffer.str();
    file.close();
    
    if (content.empty()) {
        throw runtime_error("Ошибка: файл " + filename + " пустой");
    }
    
    return content;
}

string getUtf8CharAt(const string& str, size_t index) {
    if (index >= str.length()) return "";
    
    unsigned char firstByte = str[index];
    size_t charLen = 1;
    if ((firstByte & 0xE0) == 0xC0) charLen = 2;
    else if ((firstByte & 0xF0) == 0xE0) charLen = 3;
    else if ((firstByte & 0xF8) == 0xF0) charLen = 4;
    
    if (index + charLen <= str.length()) {
        return str.substr(index, charLen);
    }
    return "";
}

vector<string> splitUtf8String(const string& text) {
    vector<string> chars;
    for (size_t i = 0; i < text.length();) {
        string ch = getUtf8CharAt(text, i);
        if (ch.empty()) break;
        chars.push_back(ch);
        i += ch.length();
    }
    return chars;
}

string transformRussianChar(const string& ch) {
    static const vector<string> upper = {
        "А","Б","В","Г","Д","Е","Ё","Ж","З","И","Й","К","Л","М","Н","О",
        "П","Р","С","Т","У","Ф","Х","Ц","Ч","Ш","Щ","Ъ","Ы","Ь","Э","Ю","Я"
    };

    static const vector<string> lower = {
        "а","б","в","г","д","е","ё","ж","з","и","й","к","л","м","н","о",
        "п","р","с","т","у","ф","х","ц","ч","ш","щ","ъ","ы","ь","э","ю","я"
    };

    for (size_t i = 0; i < upper.size(); i++) {
        if (ch == upper[i]) {
            return upper[upper.size() - 1 - i];
        }
    }

    for (size_t i = 0; i < lower.size(); i++) {
        if (ch == lower[i]) {
            return lower[lower.size() - 1 - i];
        }
    }

    return ch;
}

string atbashTransform(const string& text, bool isRussian) {
    string result;
    
    if (isRussian) {
        for (size_t i = 0; i < text.length(); ) {
            string currentChar = getUtf8CharAt(text, i);
            
            if (!currentChar.empty()) {
                result += transformRussianChar(currentChar);
                i += currentChar.length();
            } else {
                i++;
            }
        }
    } else {
        for (char c : text) {
            if (c >= 'A' && c <= 'Z') {
                result += 'Z' - (c - 'A');
            } else if (c >= 'a' && c <= 'z') {
                result += 'z' - (c - 'a');
            } else {
                result += c;
            }
        }
    }
    
    return result;
}

void writeToFile(const string& filename, const string& content) {
    ofstream file(filename);
    if (file.is_open()) {
        file << content;
        file.close();
        cout << "Успешно записано в " << filename << endl;
    } else {
        cerr << "Ошибка при записи в файл " << filename << "!" << endl;
    }
}

void runAtbash() {
    initConsole();

    cout << "Выберите язык:\n";
    cout << "1. Русский\n";
    cout << "2. Английский\n";
    cout << "3. Назад\n";
    cout << "Ваш выбор: ";
    
    int languageChoice;
    cin >> languageChoice;
    cin.ignore();
    
    bool isRussian = (languageChoice == 1);
    if (languageChoice == 3){
        return;
    }
    
    cout << "Введите имя файла с текстом: ";
    string filename;
    getline(cin, filename);

    string message;
    try {
        message = readFile(filename);
        cout << "Текст для шифрования: " << message << endl;
    } catch (const exception& e) {
        cerr << e.what() << endl;
        cout << "Возврат в главное меню.\n";
        return;  
    }

    string encrypted = atbashTransform(message, isRussian);
    cout << "Зашифрованный текст: " << encrypted << endl;
    writeToFile("encryptedAtbash.txt", encrypted);

    string decrypted = atbashTransform(encrypted, isRussian);
    cout << "Расшифрованный текст: " << decrypted << endl;
    writeToFile("decryptedAtbash.txt", decrypted);
}