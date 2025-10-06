#include <iostream>
#include <fstream>
#include <string>
#include <locale>
#include <cstring>
#pragma warning(disable : 4996)

using namespace std;

struct Student {
    char LastName[20];
    char FirstName[20];
    char Patronymic[20];
    int BookNumber;
    char Grade; // Оценка
};

void createExamSheet(const string& filename, int count) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cerr << "Ошибка открытия файла для записи.\n";
        return;
    }

    for (int i = 0; i < count; ++i) {
        Student s{};

        cout << "Введите фамилию: ";
        string tempStr;
        getline(cin, tempStr);
        strncpy(s.LastName, tempStr.c_str(), 19);
        s.LastName[19] = '\0';

        cout << "Введите имя: ";
        getline(cin, tempStr);
        strncpy(s.FirstName, tempStr.c_str(), 19);
        s.FirstName[19] = '\0';

        cout << "Введите отчество: ";
        getline(cin, tempStr);
        strncpy(s.Patronymic, tempStr.c_str(), 19);
        s.Patronymic[19] = '\0';

        cout << "Введите номер зачетной книжки: ";
        cin >> s.BookNumber;
        cin.ignore();

        cout << "Введите оценку (одна буква или цифра): ";
        cin >> s.Grade;
        cin.ignore();

        fout.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }
    fout.close();
}

void printExamSheet(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Ошибка открытия файла для чтения.\n";
        return;
    }
    Student s;
    int index = 1;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student))) {
        cout << "Студент " << index << ":\n";
        cout << "Фамилия: " << s.LastName << endl;
        cout << "Имя: " << s.FirstName << endl;
        cout << "Отчество: " << s.Patronymic << endl;
        cout << "Номер зачетки: " << s.BookNumber << endl;
        cout << "Оценка: " << s.Grade << "\n\n";
        ++index;
    }
    fin.close();
}

void updateGrade(const string& filename) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    if (!file) {
        cerr << "Ошибка открытия файла.\n";
        return;
    }
    int studentNumber;
    while (true) {
        cout << "Введите номер студента (от 1 до N), или 9999 для выхода: ";
        cin >> studentNumber;
        cin.ignore();

        if (studentNumber == 9999)
            break;

        // Узнать общее число студентов
        file.seekg(0, ios::end);
        int totalRecords = file.tellg() / sizeof(Student);
        int position = studentNumber - 1;

        if (position < 0 || position >= totalRecords) {
            cout << "Некорректный номер.\n";
            continue;
        }

        // Чтение
        file.seekg(position * sizeof(Student));
        Student s;
        file.read(reinterpret_cast<char*>(&s), sizeof(Student));

        cout << "Текущая оценка: " << s.Grade << endl;
        cout << "Введите новую оценку: ";
        cin >> s.Grade;
        cin.ignore();

        // Запись
        file.seekp(position * sizeof(Student));
        file.write(reinterpret_cast<char*>(&s), sizeof(Student));
    }
    file.close();
}

int main() {
    setlocale(LC_ALL, "");

    string filename = "C:\\Users\\Колледж\\source\\repos\\ConsoleApplication54\\File.dat";

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Создать лист студентов\n";
        cout << "2. Просмотреть лист\n";
        cout << "3. Редактировать оценку\n";
        cout << "4. Выйти\n";
        cout << "Выберите пункт: ";
        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: {
            int count;
            cout << "Введите количество студентов: ";
            cin >> count;
            cin.ignore();
            createExamSheet(filename, count);
            break;
        }
        case 2:
            printExamSheet(filename);
            break;
        case 3:
            updateGrade(filename);
            break;
        case 4:
            cout << "Выход из программы.\n";
            return 0;
        default:
            cout << "Некорректный выбор. Попробуйте снова.\n";
        }
    }

    return 0;
}