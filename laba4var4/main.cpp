#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Элементов в массиве (N<=30) N: ";
    cin >> n;
    if (n > 30) n = 30;
    else if (n < 5) n = 5;

    cout << "Начальное состояние" << endl;
    double mas[30];
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        mas[i] = -5.0 + 10.0 * (rand() / (double)RAND_MAX);
        cout << fixed << setprecision(3) << setw(8) << mas[i] << " ";
    }
    cout << endl;

    double sumOdd = 0.0;
    for (int i = 1; i < n; i += 2) {
        sumOdd += mas[i];
    }

    int firstNeg = -1, lastNeg = -1;
    for (int i = 0; i < n; i++) {
        if (mas[i] < 0.0) {
            if (firstNeg == -1) firstNeg = i;
            lastNeg = i;
        }
    }

    double sumBetween = 0.0;
    bool hasNegPair = (firstNeg != -1 && lastNeg != -1 && firstNeg < lastNeg);
    if (hasNegPair) {
        for (int i = firstNeg + 1; i < lastNeg; i++) {
            sumBetween += mas[i];
        }
    }

    int j = 0;
    for (int i = 0; i < n; i++) {
        if (fabs(mas[i]) > 1.0) {
            mas[j] = mas[i];
            j++;
        }
    }
    for (int i = j; i < n; i++) {
        mas[i] = 0.0;
    }

    cout << "Конечное состояние" << endl;
    for (int i = 0; i < n; i++) {
        cout << fixed << setprecision(3) << setw(8) << mas[i] << " ";
    }
    cout << endl;

    cout << "sum_odd = " << fixed << setprecision(3) << setw(8) << sumOdd << endl;
    if (hasNegPair) {
        cout << "sum_between_neg = " << fixed << setprecision(3) << setw(8) << sumBetween << endl;
    } else {
        cout << "sum_between_neg = (недостаточно отрицательных элементов)" << endl;
    }
    cout << "Удалено элементов (|x| <= 1): " << (n - j) << endl;

    return 0;
}