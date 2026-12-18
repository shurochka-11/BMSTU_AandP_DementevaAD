#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <clocale>
#include <cmath>

using namespace std;

struct Student {
    string surname;
    string group;
    double average;
};


bool operator<(const Student& a, const Student& b) {
    if (a.group != b.group)
        return a.group < b.group;

    return a.average < b.average;
}


template <typename T>
void selectionSort(vector<T>& a) {
    int n = static_cast<int>(a.size());

    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;

        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[minIndex])
                minIndex = j;
        }

        if (minIndex != i)
            swap(a[i], a[minIndex]);
    }
}


template <typename T>
void bubbleSort(vector<T>& a) {
    int n = static_cast<int>(a.size());
    bool swapped = true;

    for (int i = 0; i < n - 1 && swapped; ++i) {
        swapped = false;

        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j + 1] < a[j]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
    }
}


template <typename T>
void insertionSort(vector<T>& a) {
    int n = static_cast<int>(a.size());

    for (int i = 1; i < n; ++i) {
        T key = a[i];
        int j = i - 1;

        while (j >= 0 && key < a[j]) {
            a[j + 1] = a[j];
            --j;
        }

        a[j + 1] = key;
    }
}


template <typename T>
bool isSorted(const vector<T>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i] < a[i - 1])
            return false;
    }

    return true;
}


template <typename T>
bool readElement(istream& in, T& value) {
    return bool(in >> value);
}

bool readElement(istream& in, double& value) {
    return bool(in >> value) && isfinite(value);
}


bool readElement(istream& in, Student& s) {
    if (!(in >> s.surname >> s.group >> s.average))
        return false;

    return isfinite(s.average) &&
           s.average >= 2 && s.average <= 5;
}


template <typename T>
void printArray(const vector<T>& a) {
    for (const T& x : a)
        cout << x << " ";

    cout << endl;
}


void printArray(const vector<Student>& a) {
    cout << left
         << setw(22) << "Фамилия"
         << setw(18) << "Группа"
         << "Средний балл" << endl;

    for (const Student& s : a) {
        cout << left
             << setw(22) << s.surname
             << setw(18) << s.group
             << fixed << setprecision(2)
             << s.average << endl;
    }
}


template <typename T>
bool readArray(istream& in, vector<T>& a) {
    const int MAX_SIZE = 50000;
    int n;

    if (!(in >> n) || n < 0 || n > MAX_SIZE)
        return false;

    a.resize(n);

    for (T& x : a) {
        if (!readElement(in, x))
            return false;
    }

    return true;
}


template <typename T>
double timeSort(void (*sortFunction)(vector<T>&),
                vector<T>& a) {
    auto start = chrono::steady_clock::now();

    sortFunction(a);

    auto finish = chrono::steady_clock::now();

    return chrono::duration<double, milli>(
        finish - start).count();
}


template <typename T>
void testSorts(const vector<T>& source) {
    vector<T> a = source;
    vector<T> b = source;
    vector<T> c = source;

    double t1 = timeSort(selectionSort<T>, a);
    double t2 = timeSort(bubbleSort<T>, b);
    double t3 = timeSort(insertionSort<T>, c);

    cout << "\nСортировка выбором:\n";
    printArray(a);
    cout << "Проверка: "
         << (isSorted(a) ? "OK" : "Ошибка") << endl;
    cout << "Время: " << t1 << " мс\n";

    cout << "\nПузырьковая сортировка:\n";
    printArray(b);
    cout << "Проверка: "
         << (isSorted(b) ? "OK" : "Ошибка") << endl;
    cout << "Время: " << t2 << " мс\n";

    cout << "\nСортировка вставками:\n";
    printArray(c);
    cout << "Проверка: "
         << (isSorted(c) ? "OK" : "Ошибка") << endl;
    cout << "Время: " << t3 << " мс\n";
}


vector<Student> randomArray(int n, mt19937& gen) {
    const int GROUP_COUNT = 20;
    const int MIN_GRADE = 200;
    const int MAX_GRADE = 500;

    uniform_int_distribution<int> groupDist(1, GROUP_COUNT);
    uniform_int_distribution<int> gradeDist(MIN_GRADE,
                                            MAX_GRADE);

    vector<Student> a(n);

    for (int i = 0; i < n; ++i) {
        a[i].surname = "Student" + to_string(i + 1);

        int groupNumber = groupDist(gen);

        a[i].group = "IU" +
            string(groupNumber < 10 ? "0" : "") +
            to_string(groupNumber);

        a[i].average = gradeDist(gen) / 100.0;
    }

    return a;
}


vector<Student> nearlySortedArray(int n, mt19937& gen) {
    vector<Student> a = randomArray(n, gen);

    insertionSort(a);

    if (n < 2)
        return a;

    const int PERCENT = 100;
    int swapsCount = n / (2 * PERCENT);

    uniform_int_distribution<int> dist(0, n - 1);

    for (int i = 0; i < swapsCount; ++i) {
        int first = dist(gen);
        int second = dist(gen);

        swap(a[first], a[second]);
    }

    return a;
}


void benchmark(bool nearlySorted) {
    const int sizes[] = {1000, 5000, 20000, 50000};
    const int RUNS = 5;

    mt19937 gen(42);

    if (nearlySorted)
        cout << "\nПочти отсортированные массивы\n";
    else
        cout << "\nСлучайные массивы\n";

    cout << right << fixed << setprecision(3);

    cout << setw(8) << "N"
         << setw(16) << "Selection"
         << setw(16) << "Bubble"
         << setw(16) << "Insertion" << endl;

    for (int n : sizes) {
        double t1 = 0;
        double t2 = 0;
        double t3 = 0;

        for (int k = 0; k < RUNS; ++k) {
            vector<Student> source;

            if (nearlySorted)
                source = nearlySortedArray(n, gen);
            else
                source = randomArray(n, gen);

            vector<Student> a = source;
            vector<Student> b = source;
            vector<Student> c = source;

            t1 += timeSort(selectionSort<Student>, a);
            t2 += timeSort(bubbleSort<Student>, b);
            t3 += timeSort(insertionSort<Student>, c);

            if (!isSorted(a) ||
                !isSorted(b) ||
                !isSorted(c)) {
                cout << "Ошибка сортировки!\n";
                return;
            }
        }

        cout << setw(8) << n
             << setw(16) << t1 / RUNS
             << setw(16) << t2 / RUNS
             << setw(16) << t3 / RUNS
             << endl;
    }

    cout << "Время указано в миллисекундах.\n";
}


template <typename T>
void inputData() {
    int mode;
    vector<T> a;

    cout << "\n1 - Ввод с клавиатуры\n";
    cout << "2 - Ввод из файла\n";
    cout << "Выберите способ ввода: ";

    if (!(cin >> mode)) {
        cout << "Ошибка ввода.\n";
        return;
    }

    if (mode == 1) {
        cout << "Введите количество элементов и данные:\n";

        if (!readArray(cin, a)) {
            cout << "Некорректные данные.\n";
            return;
        }
    }
    else if (mode == 2) {
        string filename;

        cout << "Введите имя файла: ";
        cin >> filename;

        ifstream file(filename);

        if (!file || !readArray(file, a)) {
            cout << "Ошибка чтения файла.\n";
            return;
        }
    }
    else {
        cout << "Неверный пункт меню.\n";
        return;
    }

    cout << "\nИсходный массив:\n";
    printArray(a);

    testSorts(a);
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int choice;

    cout << "Лабораторная работа 9. Вариант 4\n";
    cout << "Алгоритмы сортировки\n\n";

    cout << "1 - Сортировка целых чисел\n";
    cout << "2 - Сортировка вещественных чисел\n";
    cout << "3 - Сортировка студентов\n";
    cout << "4 - Исследование времени сортировок\n";
    cout << "0 - Выход\n";

    cout << "\nВыберите пункт: ";

    if (!(cin >> choice)) {
        cout << "Ошибка ввода.\n";
        return 1;
    }

    switch (choice) {
        case 1:
            inputData<int>();
            break;

        case 2:
            inputData<double>();
            break;

        case 3:
            cout << "Формат: фамилия группа средний балл\n";
            inputData<Student>();
            break;

        case 4:
            benchmark(false);
            benchmark(true);
            break;

        case 0:
            return 0;

        default:
            cout << "Неверный пункт меню.\n";
            return 1;
    }

    return 0;
}
