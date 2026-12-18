#include <iostream>
#include <string>
#include <clocale>

int myStrLen(const char s[]) {
    int n = 0;
    while (s[n] != '\0') ++n;
    return n;
}

void myReverse(char s[], int i, int j) {
    while (i < j) {
        char t = s[i];
        s[i] = s[j];
        s[j] = t;
        ++i;
        --j;
    }
}

void reverseWords(char s[]) {
    int n = myStrLen(s);

    myReverse(s, 0, n - 1);

    int i = 0;

    while (i < n) {
        while (i < n && s[i] == ' ') ++i;

        int start = i;

        while (i < n && s[i] != ' ') ++i;

        myReverse(s, start, i - 1);
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    char s[256];

    std::cout << "Лабораторная работа. Вариант 4\n";
    std::cout << "Введите строку: ";

    if (!std::cin.getline(s, 256)) {
        std::cout << "Ошибка ввода строки\n";
        return 1;
    }

    reverseWords(s);

    std::cout << "Результат: " << s << '\n';

    return 0;
}
