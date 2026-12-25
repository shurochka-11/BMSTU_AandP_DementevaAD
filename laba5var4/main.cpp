
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <iomanip>

using namespace std;

typedef vector<vector<int>> Matrix;

Matrix MakeMatr(int n)
{
    Matrix matr(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            matr[i][j] = rand() % 11 - 5;

    return matr;
}

void PrintMatr(const Matrix &matr, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(5) << matr[i][j];

        cout << endl;
    }
}

void RowProduct(const Matrix &matr, int n)
{
    bool found = false;

    for (int i = 0; i < n; i++)
    {
        bool negative = false;
        long long product = 1;

        for (int j = 0; j < n; j++)
        {
            if (matr[i][j] < 0)
            {
                negative = true;
                break;
            }

            product *= matr[i][j];
        }

        if (!negative)
        {
            cout << "Строка " << i + 1
                 << ": произведение = " << product << endl;

            found = true;
        }
    }

    if (!found)
        cout << "Строк без отрицательных элементов нет." << endl;
}

int MaxDiagonalSum(const Matrix &matr, int n)
{
    int maxSum = matr[0][n - 1];

    for (int k = 1; k < n; k++)
    {
        int sum1 = 0;
        int sum2 = 0;

        for (int i = 0; i < n - k; i++)
        {
            sum1 += matr[i][i + k];
            sum2 += matr[i + k][i];
        }

        if (sum1 > maxSum)
            maxSum = sum1;

        if (sum2 > maxSum)
            maxSum = sum2;
    }

    return maxSum;
}

int main()
{
    setlocale(LC_ALL, "");
    srand(time(nullptr));

    int n;

    cout << "Введите размер квадратной матрицы: ";

    if (!(cin >> n) || n < 2 || n > 20)
    {
        cout << "Некорректный размер матрицы." << endl;
        return 1;
    }

    Matrix matr = MakeMatr(n);

    cout << "\nИсходная матрица:" << endl;
    PrintMatr(matr, n);

    cout << "\nЗадание 1:" << endl;
    RowProduct(matr, n);

    cout << "\nЗадание 2:" << endl;
    cout << "Максимальная сумма диагонали: "
         << MaxDiagonalSum(matr, n) << endl;

    return 0;
}
