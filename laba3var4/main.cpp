#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double xStart, xEnd, dx, eps;
    cout << "X начало: ";
    cin >> xStart;
    cout << "X конец: ";
    cin >> xEnd;
    cout << "Шаг dx: ";
    cin >> dx;
    cout << "Точность eps: ";
    cin >> eps;
    cout << endl;

    cout << setw(10) << "X" << setw(15) << "Y" << setw(10) << "N" << endl;
    cout << "--------------------------------------" << endl;

    for (double x = xStart; x <= xEnd + dx / 2; x += dx) {
        double sum = 0.0;
        double term = x;
        int n = 0;

        if (fabs(x) <= 1.0) {
            while (fabs(term) > eps) {
                sum += term;
                n++;
                term = -term * x * (2.0 * n - 1) / (2.0 * n + 1);
            }
        }

        cout << fixed << setprecision(4)
             << setw(10) << x
             << setw(15) << sum
             << setw(10) << n << endl;
    }

    return 0;
}