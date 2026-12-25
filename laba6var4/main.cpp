
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include <iomanip>

using namespace std;

void Lab1()
{
    ifstream fin("lab1_in.txt");
    ofstream fout("lab1_out.txt");

    if (!fin.is_open() || !fout.is_open())
    {
        cout << "Ошибка открытия файлов ЛР1" << endl;
        return;
    }

    double a, z1, z2;

    fout << fixed << setprecision(6);
    fout << "a\tz1\tz2" << endl;

    while (fin >> a)
    {
        fout << a << "\t";

        double d = cos(a) - 2 * sin(a) * sin(2 * a);

        if (abs(d) < 1e-10)
            fout << "Ошибка\t";
        else
        {
            z1 = (2 * cos(a) * sin(2 * a) - sin(a)) / d;
            fout << z1 << "\t";
        }

        if (abs(cos(3 * a)) < 1e-10)
            fout << "Ошибка";
        else
        {
            z2 = tan(3 * a);
            fout << z2;
        }

        fout << endl;
    }

    fin.close();
    fout.close();
}

int OddSum(const int a[], int n)
{
    int sum = 0;

    for (int i = 1; i < n; i += 2)
        sum += a[i];

    return sum;
}

int NegativeSum(const int a[], int n)
{
    int first = -1;
    int last = -1;
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            if (first == -1)
                first = i;

            last = i;
        }
    }

    if (first != -1)
        for (int i = first + 1; i < last; i++)
            sum += a[i];

    return sum;
}

void ChangeArray(int a[], int n)
{
    int k = 0;

    for (int i = 0; i < n; i++)
        if (abs(a[i]) > 1)
            a[k++] = a[i];

    while (k < n)
        a[k++] = 0;
}

void Lab4()
{
    ifstream fin("lab4_in.txt");
    ofstream fout("lab4_out.txt");

    if (!fin.is_open() || !fout.is_open())
    {
        cout << "Ошибка открытия файлов ЛР4" << endl;
        return;
    }

    int n;
    int a[30];

    if (!(fin >> n) || n < 5 || n > 30)
        return;

    for (int i = 0; i < n; i++)
        if (!(fin >> a[i]) || a[i] < -5 || a[i] > 5)
            return;

    fout << "Исходный массив:" << endl;

    for (int i = 0; i < n; i++)
        fout << a[i] << " ";

    fout << endl;

    fout << "Сумма элементов с нечётными индексами: "
         << OddSum(a, n) << endl;

    fout << "Сумма между отрицательными элементами: "
         << NegativeSum(a, n) << endl;

    ChangeArray(a, n);

    fout << "Изменённый массив:" << endl;

    for (int i = 0; i < n; i++)
        fout << a[i] << " ";

    fout << endl;

    fin.close();
    fout.close();
}

typedef vector<vector<int>> Matrix;

void RowProduct(ofstream &fout, const Matrix &a, int n)
{
    bool found = false;

    for (int i = 0; i < n; i++)
    {
        bool negative = false;
        long long product = 1;

        for (int j = 0; j < n; j++)
        {
            if (a[i][j] < 0)
            {
                negative = true;
                break;
            }

            product *= a[i][j];
        }

        if (!negative)
        {
            fout << "Строка " << i + 1
                 << ": произведение = " << product << endl;

            found = true;
        }
    }

    if (!found)
        fout << "Подходящих строк нет." << endl;
}

int MaxDiagonalSum(const Matrix &a, int n)
{
    int maxSum = a[0][n - 1];

    for (int k = 1; k < n; k++)
    {
        int sum1 = 0;
        int sum2 = 0;

        for (int i = 0; i < n - k; i++)
        {
            sum1 += a[i][i + k];
            sum2 += a[i + k][i];
        }

        if (sum1 > maxSum)
            maxSum = sum1;

        if (sum2 > maxSum)
            maxSum = sum2;
    }

    return maxSum;
}

void Lab5()
{
    ifstream fin("lab5_in.txt");
    ofstream fout("lab5_out.txt");

    if (!fin.is_open() || !fout.is_open())
    {
        cout << "Ошибка открытия файлов ЛР5" << endl;
        return;
    }

    int n;

    if (!(fin >> n) || n < 2 || n > 20)
        return;

    Matrix a(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (!(fin >> a[i][j]) ||
                a[i][j] < -5 || a[i][j] > 5)
                return;

    fout << "Исходная матрица:" << endl;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            fout << setw(5) << a[i][j];

        fout << endl;
    }

    RowProduct(fout, a, n);

    fout << "Максимальная сумма диагонали: "
         << MaxDiagonalSum(a, n) << endl;

    fin.close();
    fout.close();
}

int main()
{
    Lab1();
    Lab4();
    Lab5();

    cout << "Обработка завершена." << endl;

    return 0;
}
