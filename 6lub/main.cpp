#include "fraction.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

int VvestiCeloe(const char* podskazka) {
    int x;
    while (true) {
        cout << podskazka;
        if (cin >> x) {
            return x;
        }
        cout << "Tak nelzya, vvedite celoe chislo" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

PravilnayaDrob VvestiDrob(const char* nazvanie) {
    while (true) {
        cout << endl << "Vvod drobi (" << nazvanie << "):" << endl;
        int a = VvestiCeloe("Vvedite chislitel: ");
        int b = VvestiCeloe("Vvedite znamenatel: ");
        try {
            return PravilnayaDrob(a, b);
        } catch (const invalid_argument& e) {
            cout << e.what() << ". Poprobuyte snova." <<endl;
        }
    }
}

int main() {
    PravilnayaDrob d1 = VvestiDrob("pervaya drob");
    PravilnayaDrob d2 = VvestiDrob("vtoraya drob");

    PravilnayaDrob kopiya(d1);
    cout << endl << "Kopiya pervoy drobi: ";
    kopiya.Pechat();
    cout << " (getChislitel = " << kopiya.getChislitel()
         << ", getZnamenatel = " << kopiya.getZnamenatel() << ")" << endl;

    cout << endl << "Rezultaty:" << endl;

    // Сложение
    PravilnayaDrob summa = d1.Slozhenie(d2);
    cout << "Slozhenie: ";
    d1.Pechat();
    cout << " + ";
    d2.Pechat();
    cout << " = ";
    summa.Pechat();
    cout << endl;

    // Умножение
    PravilnayaDrob proizvedenie = d1.Umnozhenie(d2);
    cout << "Umnozhenie: ";
    d1.Pechat();
    cout << " * ";
    d2.Pechat();
    cout << " = ";
    proizvedenie.Pechat();
    cout << endl;

    // Деление
    try {
        PravilnayaDrob chastnoe = d1.Delenie(d2);
        cout << "Delenie: ";
        d1.Pechat();
        cout << " / ";
        d2.Pechat();
        cout << " = ";
        chastnoe.Pechat();
        cout << endl;
    } catch (const invalid_argument& e) {
        cout << "Delenie: " << e.what() << endl;
    }

    return 0;
}