
#include <iostream>
#include <cmath>

using namespace std;

int main() {
    setlocale(LC_ALL, "RU");

    double x, y;
    int flag = 0;

    cout << "Введите координаты X и Y для точки:" << endl;
    cout << "X = ";
    cin >> x;
    cout << "Y = ";
    cin >> y;

    if ((x >= -9 && x <= -5) && (y >= 0) && ((x + 7) * (x + 7) + y * y <= 4)) {
        flag = 1;
    }
    else if ((x > -5 && x <= 0) && (y >= 0 && y <= 2) && (y <= -0.5 * x)) {
        flag = 1;
    }
    else if ((x > 0 && x <= M_PI) && (y >= 0) && (y <= sin(x))) {
        flag = 1;
    }
    else if ((x > M_PI && x <= 5) && (y >= 0) && (y <= x - M_PI)) {
        flag = 1;
    }

    if (flag) {
        cout << "Точка попадает в область." << endl;
    }
    else {
        cout << "Точка не попадает в область." << endl;
    }

    return 0;
}