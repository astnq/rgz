#include "password.h"
#include <iostream>
#include <string>

using namespace std;

bool checkPassword() {
    const string correctPassword = "3719";
    int attempts = 3;
    
    cout << "\n[Система шифрования]" << endl;
    
    while (attempts > 0) {
        cout << "Пароль: ";
        
        string inputPassword = "";
        char ch;
        
        while (true) {
            ch = getchar();
            
            if (ch == '\n' || ch == '\r') {
                break;
            } else if (ch == '\b' || ch == 127) {
                if (!inputPassword.empty()) {
                    inputPassword.pop_back();
                    cout << "\b \b";
                }
            } else {
                inputPassword += ch;
                cout << '*';
            }
        }
        
        cout << endl;
        
        if (inputPassword == correctPassword) {
            return true;
        } else {
            attempts--;
            if (attempts > 0) {
                cout << "Неверно! Осталось попыток: " << attempts << endl;
            } else {
                cout << "Доступ запрещен!" << endl;
            }
        }
    }
    
    return false;
}