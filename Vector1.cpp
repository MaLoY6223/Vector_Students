#include <iostream>
#include <string>
#include <fstream>
#include <Windows.h>
#include <limits>
#include <vector>
#include <algorithm>

using namespace std;

struct Student
{
    string name;
    string surname;
    int group;
    int age;
};

vector<Student> students;
const string FILE_OF_DATA = "MyFile.txt";

void clearInputBuffer()
{
    cin.clear();
    cin.ignore(256, '\n');
}

bool containsOnlyLetters(const string& str)
{
    for (char c : str)
    {
        if (!isalpha(c) && c != ' ' && c != '-')
            return false;
    }
    return !str.empty();
}

bool isValidAge(int age)
{
    return age >= 16 && age <= 100;
}

bool isValidName(const string& name)
{
    return !name.empty() && containsOnlyLetters(name) && name.length() <= 50;
}

int getValidatedInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail())
        {
            cout << "Ошибка! Введите целое число.\n";
            clearInputBuffer();
        }
        else
        {
            clearInputBuffer();
            return value;
        }
    }
}

string getValidatedString(const string& prompt, bool isName = false)
{
    string value;
    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (value.empty())
        {
            cout << "Ошибка! Поле не может быть пустым.\n";
            continue;
        }

        if (isName && !isValidName(value))
        {
            cout << "Ошибка! Допускаются только буквы, пробелы и дефисы. Максимальная длина - 50 символов.\n";
            continue;
        }

        return value;
    }
}

void SortStudents()
{
    sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.name < b.name;
        });
}

void saveToFile()
{
    ofstream fout(FILE_OF_DATA);
    if (!fout)
    {
        cout << "Ошибка открытия файла для записи\n";
        return;
    }

    fout << students.size() << endl;
    for (const auto& s : students)
    {
        fout << s.name << " " << s.surname << " " << s.age << " " << s.group << endl;
    }
    fout.close();
}

void loadFile()
{
    ifstream fin(FILE_OF_DATA);
    if (!fin)
    {
        cout << "Файл не найден. Будет создан новый при сохранении.\n";
        return;
    }

    int count;
    fin >> count;
    students.reserve(count);
    if (fin.fail() || count < 0)
    {
        cout << "Ошибка чтения файла: некорректное количество студентов\n";
        fin.close();
        return;
    }

    students.clear();
    for (int i = 0; i < count; i++)
    {
        Student s;
        fin >> s.name >> s.surname >> s.age >> s.group;
        if (fin.fail())
        {
            cout << "Ошибка чтения данных студента " << i + 1 << "\n";
            students.clear();
            fin.close();
            return;
        }
        students.push_back(s);
    }
    fin.close();
    SortStudents();
}

void showMenu()
{
    cout << "\n ========= Меню =========\n";
    cout << "1. Показать всех студентов\n";
    cout << "2. Добавить студента\n";
    cout << "3. Изменить студента\n";
    cout << "4. Удалить студента\n";
    cout << "5. Поиск студентов\n";
    cout << "0. Выход\n";
    cout << "Выберите пункт: ";
}

void showStudents()
{
    if (students.empty())
    {
        cout << "Список студентов пуст.\n";
        return;
    }

    cout << "\n=== Список студентов ===\n";
    for (size_t i = 0; i < students.size(); i++)
    {
        cout << i + 1 << ". " << students[i].name << " "
            << students[i].surname << ", возраст: "
            << students[i].age << ", группа: "
            << students[i].group << endl;
    }
}

void addStudent()
{
    Student s;
    s.name = getValidatedString("Введите имя: ", true);
    s.surname = getValidatedString("Введите фамилию: ", true);

    while (true)
    {
        s.age = getValidatedInt("Введите возраст: ");
        if (isValidAge(s.age))
            break;
        cout << "Ошибка! Возраст должен быть от 16 до 100 лет.\n";
    }

    s.group = getValidatedInt("Введите номер группы: ");
    students.push_back(s);

    cout << "Студент " << s.name << " " << s.surname << " успешно добавлен.\n";
    saveToFile();
    students.push_back(s);
    SortStudents();

}

void searchStudents()
{
    if (students.empty())
    {
        cout << "Список пуст.\n";
        return;
    }

    string sudentSurname;
    bool isFound = false;
    cout << "Введите фамилию студента для поиска: ";
    cin >> sudentSurname;

    for (size_t i = 0; i < students.size(); i++)
    {
        if (students[i].surname == sudentSurname)
        {
            cout << i + 1 << ". " << students[i].name << " " << students[i].surname
                << ", возраст: " << students[i].age << ", группа: " << students[i].group << endl;
            isFound = true;
        }
    }

    if (!isFound)
    {
        cout << "Студент не найден.\n";
    }
}

void changeStudent()
{
    if (students.empty())
    {
        cout << "Нет студентов для изменения.\n";
        return;
    }

    showStudents();
    int index = getValidatedInt("Введите номер студента для изменения: ");

    if (index <= 0 || index > students.size())
    {
        cout << "Неправильный номер. Допустимый диапазон: 1-" << students.size() << "\n";
        return;
    }

    index--;
    cout << "Изменение студента: " << students[index].name << " " << students[index].surname << endl;

    students[index].name = getValidatedString("Введите новое имя: ", true);
    students[index].surname = getValidatedString("Введите новую фамилию: ", true);
    students[index].group = getValidatedInt("Введите новую группу: ");

    while (true)
    {
        students[index].age = getValidatedInt("Введите новый возраст: ");
        if (isValidAge(students[index].age))
            break;
        cout << "Ошибка! Возраст должен быть от 16 до 100 лет.\n";
    }

    cout << "Данные студента успешно обновлены.\n";
    SortStudents();
    saveToFile();
}

void deleteStudent()
{
    if (students.empty())
    {
        cout << "Нет студентов для удаления.\n";
        return;
    }

    showStudents();
    int index = getValidatedInt("Введите номер студента для удаления: ");

    if (index <= 0 || index > students.size())
    {
        cout << "Неправильный номер. Допустимый диапазон: 1-" << students.size() << "\n";
        return;
    }

    index--;
    string deletedName = students[index].name;
    string deletedSurname = students[index].surname;

    students.erase(students.begin() + index);

    cout << "Студент " << deletedName << " " << deletedSurname << " успешно удалён.\n";
    saveToFile();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    loadFile();

    while (true)
    {
        showMenu();
        int choice = getValidatedInt("");

        switch (choice)
        {
        case 1:
            showStudents();
            break;
        case 2:
            addStudent();
            break;
        case 3:
            changeStudent();
            break;
        case 4:
            deleteStudent();
            break;
        case 5:
            searchStudents();
            break;
        case 0:
            cout << "Программа завершена. До свидания!\n";
            return 0;
        default:
            cout << "Неверный выбор! Пожалуйста, выберите пункт от 0 до 5.\n";
        }
    }
}
