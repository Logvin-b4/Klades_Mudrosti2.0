#include <iostream>
#include <algorithm>
#include <limits>
#include "manager.h"
using namespace std;

int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Неверный ввод. Введите целое число.\n";
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int main() {
    setlocale(0, "");
    Manager m;
    string command;

    cout << "Программа Кладезь мудрости\n";
    cout << "Доступные команды: ADD, REM, PRINT, EXIT\n";

    while (true) {
        cout << "\nВведите команду: ";
        if (!(cin >> command)) break;
        transform(command.begin(), command.end(), command.begin(), ::toupper);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (command == "ADD") {
            int type = readInt("1 - Афоризм, 2 - Пословица: ");
            string content = readLine("Содержание: ");
            int year = readInt("Год: ");

            if (type == 1) {
                string author = readLine("Автор: ");
                m.addAphorism(content, author, year);
            }
            else if (type == 2) {
                string country = readLine("Страна: ");
                m.addProverb(content, country, year);
            }
            else {
                cout << "Неверный тип. Операция отменена.\n";
            }
        }
        else if (command == "REM") {
            cout << "Выберите поле для удаления:\n";
            cout << "1 - Содержание\n2 - Автор (только афоризмы)\n3 - Страна (только пословицы)\n4 - Год\n";
            int choice = readInt("Ваш выбор: ");

            switch (choice) {
            case 1: {
                string key = readLine("Введите ключ по содержанию: ");
                m.removeByContent(key);
                break;
            }
            case 2: {
                string author = readLine("Введите автора: ");
                m.removeByAuthor(author);
                break;
            }
            case 3: {
                string country = readLine("Введите страну: ");
                m.removeByCountry(country);
                break;
            }
            case 4: {
                int year = readInt("Введите год: ");
                m.removeByYear(year);
                break;
            }
            default:
                cout << "Неверный выбор поля.\n";
            }
        }
        else if (command == "PRINT") {
            m.printAll(cout);
        }
        else if (command == "EXIT") break;
        else cout << "Неизвестная команда!\n";
    }

    return 0;
}
