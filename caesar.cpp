#include "caesar.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>
#include <locale>
#include <limits>
#include <iomanip>

using namespace std;

struct UTF8Char {
    string bytes;
    
    UTF8Char() = default;
    UTF8Char(const string& b) : bytes(b) {}
    
    bool operator==(const UTF8Char& other) const {
        return bytes == other.bytes;
    }
    
    bool operator!=(const UTF8Char& other) const {
        return bytes != other.bytes;
    }
};

static const vector<UTF8Char> RUS_UPPER = {
    UTF8Char(string({(char)0xD0, (char)0x90})), // А
    UTF8Char(string({(char)0xD0, (char)0x91})), // Б
    UTF8Char(string({(char)0xD0, (char)0x92})), // В
    UTF8Char(string({(char)0xD0, (char)0x93})), // Г
    UTF8Char(string({(char)0xD0, (char)0x94})), // Д
    UTF8Char(string({(char)0xD0, (char)0x95})), // Е
    UTF8Char(string({(char)0xD0, (char)0x81})), // Ё
    UTF8Char(string({(char)0xD0, (char)0x96})), // Ж
    UTF8Char(string({(char)0xD0, (char)0x97})), // З
    UTF8Char(string({(char)0xD0, (char)0x98})), // И
    UTF8Char(string({(char)0xD0, (char)0x99})), // Й
    UTF8Char(string({(char)0xD0, (char)0x9A})), // К
    UTF8Char(string({(char)0xD0, (char)0x9B})), // Л
    UTF8Char(string({(char)0xD0, (char)0x9C})), // М
    UTF8Char(string({(char)0xD0, (char)0x9D})), // Н
    UTF8Char(string({(char)0xD0, (char)0x9E})), // О
    UTF8Char(string({(char)0xD0, (char)0x9F})), // П
    UTF8Char(string({(char)0xD0, (char)0xA0})), // Р
    UTF8Char(string({(char)0xD0, (char)0xA1})), // С
    UTF8Char(string({(char)0xD0, (char)0xA2})), // Т
    UTF8Char(string({(char)0xD0, (char)0xA3})), // У
    UTF8Char(string({(char)0xD0, (char)0xA4})), // Ф
    UTF8Char(string({(char)0xD0, (char)0xA5})), // Х
    UTF8Char(string({(char)0xD0, (char)0xA6})), // Ц
    UTF8Char(string({(char)0xD0, (char)0xA7})), // Ч
    UTF8Char(string({(char)0xD0, (char)0xA8})), // Ш
    UTF8Char(string({(char)0xD0, (char)0xA9})), // Щ
    UTF8Char(string({(char)0xD0, (char)0xAA})), // Ъ
    UTF8Char(string({(char)0xD0, (char)0xAB})), // Ы
    UTF8Char(string({(char)0xD0, (char)0xAC})), // Ь
    UTF8Char(string({(char)0xD0, (char)0xAD})), // Э
    UTF8Char(string({(char)0xD0, (char)0xAE})), // Ю
    UTF8Char(string({(char)0xD0, (char)0xAF}))  // Я
};

static const vector<UTF8Char> RUS_LOWER = {
    UTF8Char(string({(char)0xD0, (char)0xB0})), // а
    UTF8Char(string({(char)0xD0, (char)0xB1})), // б
    UTF8Char(string({(char)0xD0, (char)0xB2})), // в
    UTF8Char(string({(char)0xD0, (char)0xB3})), // г
    UTF8Char(string({(char)0xD0, (char)0xB4})), // д
    UTF8Char(string({(char)0xD0, (char)0xB5})), // е
    UTF8Char(string({(char)0xD1, (char)0x91})), // ё
    UTF8Char(string({(char)0xD0, (char)0xB6})), // ж
    UTF8Char(string({(char)0xD0, (char)0xB7})), // з
    UTF8Char(string({(char)0xD0, (char)0xB8})), // и
    UTF8Char(string({(char)0xD0, (char)0xB9})), // й
    UTF8Char(string({(char)0xD0, (char)0xBA})), // к
    UTF8Char(string({(char)0xD0, (char)0xBB})), // л
    UTF8Char(string({(char)0xD0, (char)0xBC})), // м
    UTF8Char(string({(char)0xD0, (char)0xBD})), // н
    UTF8Char(string({(char)0xD0, (char)0xBE})), // о
    UTF8Char(string({(char)0xD0, (char)0xBF})), // п
    UTF8Char(string({(char)0xD1, (char)0x80})), // р
    UTF8Char(string({(char)0xD1, (char)0x81})), // с
    UTF8Char(string({(char)0xD1, (char)0x82})), // т
    UTF8Char(string({(char)0xD1, (char)0x83})), // у
    UTF8Char(string({(char)0xD1, (char)0x84})), // ф
    UTF8Char(string({(char)0xD1, (char)0x85})), // х
    UTF8Char(string({(char)0xD1, (char)0x86})), // ц
    UTF8Char(string({(char)0xD1, (char)0x87})), // ч
    UTF8Char(string({(char)0xD1, (char)0x88})), // ш
    UTF8Char(string({(char)0xD1, (char)0x89})), // щ
    UTF8Char(string({(char)0xD1, (char)0x8A})), // ъ
    UTF8Char(string({(char)0xD1, (char)0x8B})), // ы
    UTF8Char(string({(char)0xD1, (char)0x8C})), // ь
    UTF8Char(string({(char)0xD1, (char)0x8D})), // э
    UTF8Char(string({(char)0xD1, (char)0x8E})), // ю
    UTF8Char(string({(char)0xD1, (char)0x8F}))  // я
};

static const string ENG_UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static const string ENG_LOWER = "abcdefghijklmnopqrstuvwxyz";

static string readFileUTF8(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Ошибка открытия файла");
    }
    
    string content;
    file.seekg(0, ios::end);
    content.resize(file.tellg());
    file.seekg(0, ios::beg);
    file.read(&content[0], content.size());
    file.close();
    
    return content;
}

static void writeToFileUTF8(const string& filename, const string& content) {
    ofstream file(filename, ios::binary);
    if (file.is_open()) {
        file.write(content.c_str(), content.size());
        file.close();
    }
}

static size_t getUtf8CharLength(unsigned char first_byte) {
    if (first_byte <= 0x7F) return 1;
    if ((first_byte & 0xE0) == 0xC0) return 2;
    if ((first_byte & 0xF0) == 0xE0) return 3;
    if ((first_byte & 0xF8) == 0xF0) return 4;
    return 1;
}

static bool isRussianUTF8(const string& utf8_char, bool& isUpper) {
    if (utf8_char.length() != 2) return false;
    
    UTF8Char ch(utf8_char);
    
    for (const auto& letter : RUS_UPPER) {
        if (letter == ch) {
            isUpper = true;
            return true;
        }
    }
    
    for (const auto& letter : RUS_LOWER) {
        if (letter == ch) {
            isUpper = false;
            return true;
        }
    }
    
    return false;
}

static bool isEnglishASCII(char c, bool& isUpper) {
    if (c >= 'A' && c <= 'Z') {
        isUpper = true;
        return true;
    }
    if (c >= 'a' && c <= 'z') {
        isUpper = false;
        return true;
    }
    return false;
}

static int findRussianPos(const string& utf8_char, bool isUpper) {
    UTF8Char ch(utf8_char);
    const vector<UTF8Char>& alphabet = isUpper ? RUS_UPPER : RUS_LOWER;
    
    for (size_t i = 0; i < alphabet.size(); i++) {
        if (alphabet[i] == ch) {
            return i;
        }
    }
    return -1;
}

static string getRussianByPos(int pos, bool isUpper) {
    const vector<UTF8Char>& alphabet = isUpper ? RUS_UPPER : RUS_LOWER;
    
    if (pos < 0 || pos >= (int)alphabet.size()) {
        return "";
    }
    return alphabet[pos].bytes;
}

static int mod(int a, int m) {
    int result = a % m;
    if (result < 0) {
        result += m;
    }
    return result;
}

static string processCaesarFull(const string& text, int shift, bool isRussian, bool encrypt = true) {
    string result;
    
    if (!encrypt) {
        shift = -shift;
    }
    
    for (size_t i = 0; i < text.length();) {
        unsigned char first_byte = text[i];
        size_t char_len = getUtf8CharLength(first_byte);
        
        if (i + char_len > text.length()) {
            result += text[i];
            i++;
            continue;
        }
        
        string current_char = text.substr(i, char_len);
        bool isUpper = false;
        
        if (isRussian && char_len == 2) {
            if (isRussianUTF8(current_char, isUpper)) {
                int pos = findRussianPos(current_char, isUpper);
                
                if (pos != -1) {
                    int new_pos = mod(pos + shift, 33);
                    result += getRussianByPos(new_pos, isUpper);
                } else {
                    result += current_char;
                }
            } else {
                result += current_char;
            }
        }
        else if (!isRussian && char_len == 1) {
            if (isEnglishASCII(text[i], isUpper)) {
                char c = text[i];
                char new_char;
                
                if (isUpper) {
                    new_char = 'A' + mod(c - 'A' + shift, 26);
                } else {
                    new_char = 'a' + mod(c - 'a' + shift, 26);
                }
                result += new_char;
            } else {
                result += current_char;
            }
        }
        else {
            result += current_char;
        }
        
        i += char_len;
    }
    
    return result;
}

void runCaesarCipher() {
    cout << "\n[Шифр Цезаря]" << endl;
    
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
            break;
        } else {
            cout << "Неверный выбор!" << endl;
        }
    }
    
    bool isRussian = (langChoice == 1);
    
    int shift;
    cout << "Введите сдвиг: ";
    cin >> shift;
    cin.ignore();
    
    cout << "Введите имя файла: ";
    string filename;
    getline(cin, filename);

    string text;
    try {
        text = readFileUTF8(filename);
        
        if (!text.empty() && text.back() == '\n') {
            text.pop_back();
        }
        
        cout << "\nИсходный текст:" << endl;
        cout << text << endl;
        
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return;
    }

    string encrypted = processCaesarFull(text, shift, isRussian, true);
    string decrypted = processCaesarFull(encrypted, shift, isRussian, false);
    
    cout << "\nЗашифрованный текст:" << endl;
    cout << encrypted << endl;
    
    cout << "\nРасшифрованный текст:" << endl;
    cout << decrypted << endl;
    
    writeToFileUTF8("encrypted_caesar.txt", encrypted);
    writeToFileUTF8("decrypted_caesar.txt", decrypted);
    
    cout << "\nФайлы сохранены:" << endl;
    cout << "encrypted_caesar.txt" << endl;
    cout << "decrypted_caesar.txt" << endl;
    
    if (decrypted == text) {
        cout << "\n✓ Текст восстановлен корректно" << endl;
    }
}