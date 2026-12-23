#include <iostream>
#include <windows.h>
using namespace std;

bool estDannye() {
    while (cin.peek() == ' ') {
        cin.get();
    }
    if (cin.eof()) {
        return false;
    }
    if (cin.peek() == '\n') {
        return false;
    }
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    double vyruchka;
    double zapas, proizvodstvo, sklad;
    double period = 360;

    cin >> vyruchka >> zapas >> proizvodstvo >> sklad;

    if (cin.fail()) {
        cout << "Ошибка: введите выручку и три срока." << endl;
        return 1;
    }

    if (estDannye()) {
        cin >> period;
        if (cin.fail() or estDannye()) {
            cout << "Ошибка: укажите один период." << endl;
            return 1;
        }
    }

    if (vyruchka < 0 or vyruchka > 1000000000000) {
        cout << "Ошибка: выручка вне допустимых границ." << endl;
        return 1;
    }

    if (zapas < 1 or zapas > 365) {
        cout << "Ошибка: запас от 1 до 365 дней." << endl;
        return 1;
    }

    if (proizvodstvo < 1 or proizvodstvo > 365) {
        cout << "Ошибка: производство от 1 до 365 дней." << endl;
        return 1;
    }

    if (sklad < 1 or sklad > 365) {
        cout << "Ошибка: хранение от 1 до 365 дней." << endl;
        return 1;
    }

    if (period < 1 or period > 366) {
        cout << "Ошибка: период от 1 до 366 дней." << endl;
        return 1;
    }

    double zaDen = vyruchka / 365;
    double materialy = zaDen * zapas;
    double rabota = zaDen * proizvodstvo;
    double tovar = zaDen * sklad;
    double summa = materialy + rabota + tovar;

    double cikl = zapas + proizvodstvo + sklad;
    double oboroty = period / cikl;

    long long normativ = (long long)summa;

    if (vyruchka * cikl >= (normativ + 0.5) * 365) {
        normativ = normativ + 1;
    }

    cout << "Норматив оборотных средств: " << normativ << endl;
    cout.precision(15);
    cout << "Операционный цикл: " << cikl << " дней" << endl;
    cout << fixed;
    cout.precision(2);
    cout << "Коэффициент оборачиваемости: " << oboroty << endl;

    return 0;
}
