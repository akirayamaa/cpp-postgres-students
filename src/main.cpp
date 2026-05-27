#include <iostream>
#include <string>
#include <limits>
#include <pqxx/pqxx>

using namespace std;

const string CONNECTION_STRING =
    "host=localhost "
    "port=5432 "
    "dbname=students_db "
    "user=student_app "
    "password=student_password";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showStudents() {
    try {
        pqxx::connection conn(CONNECTION_STRING);
        pqxx::work tx(conn);

        pqxx::result result = tx.exec(
            "SELECT id, full_name, birth_date, group_name, email, phone "
            "FROM students "
            "ORDER BY id;"
        );

        cout << "\n=== Список студентов ===\n";

        if (result.empty()) {
            cout << "В базе данных пока нет студентов.\n";
        } else {
            for (const auto& row : result) {
                cout << "ID: " << row["id"].as<int>() << endl;
                cout << "ФИО: " << row["full_name"].as<string>() << endl;
                cout << "Дата рождения: " << row["birth_date"].as<string>() << endl;
                cout << "Группа: " << row["group_name"].as<string>() << endl;
                cout << "Email: " << row["email"].c_str() << endl;
                cout << "Телефон: " << row["phone"].c_str() << endl;
                cout << "-------------------------\n";
            }
        }

        tx.commit();
    } catch (const exception& e) {
        cerr << "Ошибка при выводе студентов: " << e.what() << endl;
    }
}

void addStudent() {
    try {
        string fullName;
        string birthDate;
        string groupName;
        string email;
        string phone;

        clearInput();

        cout << "Введите ФИО: ";
        getline(cin, fullName);

        cout << "Введите дату рождения в формате YYYY-MM-DD: ";
        getline(cin, birthDate);

        cout << "Введите группу: ";
        getline(cin, groupName);

        cout << "Введите email: ";
        getline(cin, email);

        cout << "Введите телефон: ";
        getline(cin, phone);

        pqxx::connection conn(CONNECTION_STRING);
        pqxx::work tx(conn);

        tx.exec_params(
            "INSERT INTO students (full_name, birth_date, group_name, email, phone) "
            "VALUES ($1, $2, $3, $4, $5);",
            fullName,
            birthDate,
            groupName,
            email,
            phone
        );

        tx.commit();

        cout << "Студент успешно добавлен.\n";
    } catch (const exception& e) {
        cerr << "Ошибка при добавлении студента: " << e.what() << endl;
    }
}

void updateStudent() {
    try {
        int id;
        string fullName;
        string birthDate;
        string groupName;
        string email;
        string phone;

        cout << "Введите ID студента для изменения: ";
        cin >> id;
        clearInput();

        cout << "Введите новое ФИО: ";
        getline(cin, fullName);

        cout << "Введите новую дату рождения в формате YYYY-MM-DD: ";
        getline(cin, birthDate);

        cout << "Введите новую группу: ";
        getline(cin, groupName);

        cout << "Введите новый email: ";
        getline(cin, email);

        cout << "Введите новый телефон: ";
        getline(cin, phone);

        pqxx::connection conn(CONNECTION_STRING);
        pqxx::work tx(conn);

        pqxx::result result = tx.exec_params(
            "UPDATE students "
            "SET full_name = $1, birth_date = $2, group_name = $3, email = $4, phone = $5 "
            "WHERE id = $6 "
            "RETURNING id;",
            fullName,
            birthDate,
            groupName,
            email,
            phone,
            id
        );

        tx.commit();

        if (result.empty()) {
            cout << "Студент с таким ID не найден.\n";
        } else {
            cout << "Студент успешно изменен.\n";
        }
    } catch (const exception& e) {
        cerr << "Ошибка при изменении студента: " << e.what() << endl;
    }
}

void deleteStudent() {
    try {
        int id;

        cout << "Введите ID студента для удаления: ";
        cin >> id;

        pqxx::connection conn(CONNECTION_STRING);
        pqxx::work tx(conn);

        pqxx::result result = tx.exec_params(
            "DELETE FROM students "
            "WHERE id = $1 "
            "RETURNING id;",
            id
        );

        tx.commit();

        if (result.empty()) {
            cout << "Студент с таким ID не найден.\n";
        } else {
            cout << "Студент успешно удален.\n";
        }
    } catch (const exception& e) {
        cerr << "Ошибка при удалении студента: " << e.what() << endl;
    }
}

void showMenu() {
    cout << "\n===== Меню информационной системы =====\n";
    cout << "1. Показать список студентов\n";
    cout << "2. Добавить студента\n";
    cout << "3. Изменить студента\n";
    cout << "4. Удалить студента\n";
    cout << "0. Выйти\n";
    cout << "Выберите действие: ";
}

int main() {
    int choice;

    cout << "Консольное приложение для работы с БД PostgreSQL\n";

    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            clearInput();
            cout << "Ошибка: введите число.\n";
            continue;
        }

        switch (choice) {
            case 1:
                showStudents();
                break;
            case 2:
                addStudent();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Некорректный пункт меню.\n";
                break;
        }

    } while (choice != 0);

    return 0;
}
