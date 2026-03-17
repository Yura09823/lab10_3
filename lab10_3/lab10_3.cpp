#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <windows.h>

using namespace std;

struct Entry {
    string phone;
    string room;
    int count;
    string names[4];
};

bool AddEntry(char* fname) {
    ofstream fout(fname, ios::app);
    if (!fout.is_open()) return false;

    string phone, room, name;
    int count;

    cout << "Введіть номер телефону: "; cin >> phone;
    cout << "Введіть номер приміщення: "; cin >> room;
    cout << "Кількість службовців: "; cin >> count;

    fout << phone << " " << room << " " << count;
    for (int i = 0; i < count; i++) {
        cout << "Прізвище " << i + 1 << ": ";
        cin >> name;
        fout << " " << name;
    }
    fout << endl;

    fout.close();
    return true;
}

void PrintFile(char* fname) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        cout << "Файл порожній або не існує." << endl;
        return;
    }

    string phone, room, name;
    int count;
    cout << "------------------------------------------------------------" << endl;
    cout << "| Тел | Кімн | Службовці" << endl;
    cout << "------------------------------------------------------------" << endl;

    while (fin >> phone >> room >> count) {
        cout << "| " << setw(3) << phone << " | " << setw(4) << room << " | ";
        for (int i = 0; i < count; i++) {
            fin >> name;
            cout << name << (i == count - 1 ? "" : ", ");
        }
        cout << endl;
    }
    fin.close();
}

bool SearchByPhone(char* fname, string keyPhone, string& foundRoom, string& foundPeople) {
    ifstream fin(fname);
    if (!fin.is_open()) return false;

    string phone, room, name;
    int count;
    while (fin >> phone >> room >> count) {
        if (phone == keyPhone) {
            foundRoom = room;
            foundPeople = "";
            for (int i = 0; i < count; i++) {
                fin >> name;
                foundPeople += name + (i == count - 1 ? "" : ", ");
            }
            fin.close();
            return true;
        }
        for (int i = 0; i < count; i++) fin >> name;
    }
    fin.close();
    return false;
}

bool SearchByRoom(char* fname, string keyRoom, string& foundPhone) {
    ifstream fin(fname);
    if (!fin.is_open()) return false;

    string phone, room, name;
    int count;
    while (fin >> phone >> room >> count) {
        if (room == keyRoom) {
            foundPhone = phone;
            fin.close();
            return true;
        }
        for (int i = 0; i < count; i++) fin >> name;
    }
    fin.close();
    return false;
}

bool SearchBySurname(char* fname, string keySurname, string& foundPhone, string& foundRoom) {
    ifstream fin(fname);
    if (!fin.is_open()) return false;

    string phone, room, name;
    int count;
    while (fin >> phone >> room >> count) {
        for (int i = 0; i < count; i++) {
            fin >> name;
            if (name == keySurname) {
                foundPhone = phone;
                foundRoom = room;
                fin.close();
                return true;
            }
        }
    }
    fin.close();
    return false;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    cout << "Введіть назву файлу: ";
    cin >> fname;

    int choice;
    do {
        cout << "\n--- МЕНЮ ---" << endl;
        cout << "1. Додати запис" << endl;
        cout << "2. Переглянути весь довідник" << endl;
        cout << "3. Пошук за номером телефону" << endl;
        cout << "4. Пошук за номером приміщення" << endl;
        cout << "5. Пошук за прізвищем" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: "; cin >> choice;

        string s1, s2, key;
        switch (choice) {
        case 1: AddEntry(fname); break;
        case 2: PrintFile(fname); break;
        case 3:
            cout << "Номер телефону: "; cin >> key;
            if (SearchByPhone(fname, key, s1, s2))
                cout << "Приміщення: " << s1 << "\nЛюди: " << s2 << endl;
            else cout << "Не знайдено." << endl;
            break;
        case 4:
            cout << "Номер приміщення: "; cin >> key;
            if (SearchByRoom(fname, key, s1))
                cout << "Телефон: " << s1 << endl;
            else cout << "Не знайдено." << endl;
            break;
        case 5:
            cout << "Прізвище: "; cin >> key;
            if (SearchBySurname(fname, key, s1, s2))
                cout << "Телефон: " << s1 << "\nПриміщення: " << s2 << endl;
            else cout << "Не знайдено." << endl;
            break;
        }
    } while (choice != 0);

    return 0;
}