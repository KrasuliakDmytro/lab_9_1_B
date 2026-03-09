#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

// Перелік спеціальностей
enum Speciality
{
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

// Об'єднання для третьої оцінки
union ThirdMark
{
    int programming;
    int numericalMethods;
    int pedagogy;
};

// Структура студента
struct Student
{
    string surname;
    int course;
    Speciality speciality;

    int physics;
    int math;

    ThirdMark third;
};

// Повертає назву спеціальності
string GetSpecialityName(Speciality s)
{
    switch (s)
    {
    case COMPUTER_SCIENCE: return "Комп'ютерні науки";
    case INFORMATICS: return "Інформатика";
    case MATH_ECONOMICS: return "Мат. та економіка";
    case PHYSICS_INFORMATICS: return "Фіз. та інформ.";
    case LABOR_TRAINING: return "Трудове навч.";
    }
    return "";
}

// Створення динамічного масиву студентів
Student* CreateStudents(int n)
{
    return new Student[n];
}

// Введення даних для студентів
void InputStudents(Student* s, int n)
{
    int spec;

    for (int i = 0; i < n; i++)
    {
        cout << "\nСтудент №" << i + 1 << endl;

        cout << "Прізвище: ";
        cin >> s[i].surname;

        cout << "Курс: ";
        cin >> s[i].course;

        cout << "Спеціальність:\n";
        cout << "0 - Комп'ютерні науки\n";
        cout << "1 - Інформатика\n";
        cout << "2 - Математика та економіка\n";
        cout << "3 - Фізика та інформатика\n";
        cout << "4 - Трудове навчання\n";
        cout << "Ваш вибір: ";
        cin >> spec;

        s[i].speciality = (Speciality)spec;

        cout << "Оцінка з фізики: ";
        cin >> s[i].physics;

        cout << "Оцінка з математики: ";
        cin >> s[i].math;

        if (s[i].speciality == COMPUTER_SCIENCE)
        {
            cout << "Оцінка з програмування: ";
            cin >> s[i].third.programming;
        }
        else if (s[i].speciality == INFORMATICS)
        {
            cout << "Оцінка з чисельних методів: ";
            cin >> s[i].third.numericalMethods;
        }
        else
        {
            cout << "Оцінка з педагогіки: ";
            cin >> s[i].third.pedagogy;
        }
    }
}

// Вивід таблиці студентів
void PrintStudents(Student* s, int n)
{
    cout << "\n========================================================================================================\n";
    cout << "| № |     Прізвище     | Курс |       Спеціальність       | Фіз | Мат | Прог | Числ.мет | Педаг |\n";
    cout << "--------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++)
    {
        cout << "| "
            << setw(2) << i + 1 << " | "
            << setw(16) << s[i].surname << "| "
            << setw(4) << s[i].course << " | "
            << setw(24) << GetSpecialityName(s[i].speciality) << "| "
            << setw(3) << s[i].physics << " | "
            << setw(3) << s[i].math << " | ";

        if (s[i].speciality == COMPUTER_SCIENCE)
        {
            cout << setw(4) << s[i].third.programming
                << " | "
                << setw(8) << " "
                << " | "
                << setw(5) << " ";
        }
        else if (s[i].speciality == INFORMATICS)
        {
            cout << setw(4) << " "
                << " | "
                << setw(8) << s[i].third.numericalMethods
                << " | "
                << setw(5) << " ";
        }
        else
        {
            cout << setw(4) << " "
                << " | "
                << setw(8) << " "
                << " | "
                << setw(5) << s[i].third.pedagogy;
        }

        cout << " |\n";
    }

    cout << "========================================================================================================\n";
}

// Обчислення середнього балу
double Average(Student s)
{
    int thirdMark;

    if (s.speciality == COMPUTER_SCIENCE)
        thirdMark = s.third.programming;
    else if (s.speciality == INFORMATICS)
        thirdMark = s.third.numericalMethods;
    else
        thirdMark = s.third.pedagogy;

    return (s.physics + s.math + thirdMark) / 3.0;
}

// Пошук студента з мінімальним середнім балом
int FindMinAverageIndex(Student* s, int n)
{
    int index = 0;
    double minAvg = Average(s[0]);

    for (int i = 1; i < n; i++)
    {
        if (Average(s[i]) < minAvg)
        {
            minAvg = Average(s[i]);
            index = i;
        }
    }

    return index;
}

// Підрахунок оцінок "3"
void CountSatisfactory(Student* s, int n,
    int& phys3, int& math3, int& prog3, int& num3, int& ped3)
{
    phys3 = math3 = prog3 = num3 = ped3 = 0;

    for (int i = 0; i < n; i++)
    {
        if (s[i].physics == 3) phys3++;
        if (s[i].math == 3) math3++;

        if (s[i].speciality == COMPUTER_SCIENCE)
        {
            if (s[i].third.programming == 3) prog3++;
        }
        else if (s[i].speciality == INFORMATICS)
        {
            if (s[i].third.numericalMethods == 3) num3++;
        }
        else
        {
            if (s[i].third.pedagogy == 3) ped3++;
        }
    }
}

int main()
{
    SetConsoleCP(1251);        
    SetConsoleOutputCP(1251);
    int n;

    cout << "Кількість студентів: ";
    cin >> n;

    Student* students = CreateStudents(n);

    InputStudents(students, n);

    PrintStudents(students, n);

    int minIndex = FindMinAverageIndex(students, n);

    cout << "\nСтудент з найменшим середнім балом: "
        << students[minIndex].surname << endl;

    int phys3, math3, prog3, num3, ped3;

    CountSatisfactory(students, n, phys3, math3, prog3, num3, ped3);

    cout << "\nКількість оцінок '3':\n";
    cout << "Фізика: " << phys3 << endl;
    cout << "Математика: " << math3 << endl;
    cout << "Програмування: " << prog3 << endl;
    cout << "Чисельні методи: " << num3 << endl;
    cout << "Педагогіка: " << ped3 << endl;

    delete[] students;

    return 0;
}