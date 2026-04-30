#include <iostream>
#include <string>
#include <limits>
#include "password.h"
#include "table_transposition.h"
#include "caesar.h"
#include "atbash.h"  

using namespace std;

void showMenu() {
    cout << "\n[Меню] Выберите шифр:" << endl;
    cout << "1 — Табличная перестановка" << endl;
    cout << "2 — Шифр Цезаря" << endl;
    cout << "3 — Табличная замена" << endl;  
    cout << "4 — Выход" << endl;
    cout << "> ";
}

int main() {
    if (!checkPassword()) {
        return 0;
    }
    
    int choice;
    do {
        showMenu();
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите число от 1 до 4." << endl;
            continue;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch(choice) {
            case 1:
                runTableTransposition();
                break;
            case 2:
                runCaesarCipher();
                break;
            case 3:
                runAtbash(); 
                break;
            case 4:
                cout << "\nВыход из программы." << endl;
                break;
            default:
                cout << "Неверный выбор! Введите число от 1 до 4." << endl;
        }
    } while (choice != 4);
    
    return 0;
}