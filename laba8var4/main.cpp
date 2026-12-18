#include <iostream>
#include <string>
#include <clocale>

using namespace std;


void reverseString(wstring& s, int left, int right) {
    if (left >= right)
        return;

    wchar_t temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    reverseString(s, left + 1, right - 1);
}


bool isPalindrome(const wstring& s, int left, int right) {
    if (left >= right)
        return true;

    if (s[left] != s[right])
        return false;

    return isPalindrome(s, left + 1, right - 1);
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    const int MAX_LENGTH = 1000;
    wstring s;

    wcout << L"Лабораторная работа 8. Вариант 4" << endl;
    wcout << L"Введите строку: ";

    if (!getline(wcin, s) || s.empty()) {
        wcout << L"Ошибка: строка не введена." << endl;
        return 1;
    }

    if (s.size() > MAX_LENGTH) {
        wcout << L"Ошибка: слишком длинная строка." << endl;
        return 1;
    }

    int n = static_cast<int>(s.size());

    bool palindrome = isPalindrome(s, 0, n - 1);

    wcout << L"Исходная строка: " << s << endl;

    reverseString(s, 0, n - 1);

    wcout << L"Перевернутая строка: " << s << endl;

    if (palindrome)
        wcout << L"Строка является палиндромом." << endl;
    else
        wcout << L"Строка не является палиндромом." << endl;

    return 0;
}
