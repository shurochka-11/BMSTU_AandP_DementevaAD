#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    setlocale(LC_ALL, "RU");


    double a, z1, z2;

    cout << "Laboratornaya rabota 1. Variant 4" << endl;
    cout << "Vvedite parametr a: ";
    cin >> a;

    // proverka ODZ
    double znam1 = cos(a) - 2 * sin(a) * sin(2 * a);
    double znam2 = cos(3 * a);

    if (znam1 == 0 || znam2 == 0) {
        cout << "Funkciya ne opredelena dlya dannogo a" << endl;
        return 0;
    }

    // vychislenie z1
    z1 = (2 * cos(a) * sin(2 * a) - sin(a)) / (cos(a) - 2 * sin(a) * sin(2 * a));

    // vychislenie z2
    z2 = tan(3 * a);

    cout << endl;
    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;

    return 0;
}
