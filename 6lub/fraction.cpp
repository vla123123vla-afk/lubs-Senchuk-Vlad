#include "fraction.h"
#include <iostream>
#include <stdexcept>

using namespace std;

namespace {
    int Nod(int a, int b) {
        if (a < 0) {
            a = -a;
        }
        if (b < 0) {
            b = -b;
        }
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return (a == 0) ? 1 : a;
    }
}

void PravilnayaDrob::Sokratit() {
    if (znamenatel == 0) {
        throw invalid_argument("Znamenatel ne mozhet byt ravnym 0");
    }

    if (znamenatel < 0) {
        chislitel = -chislitel;
        znamenatel = -znamenatel;
    }

    int delitel = Nod(chislitel, znamenatel);
    chislitel /= delitel;
    znamenatel /= delitel;
}

PravilnayaDrob::PravilnayaDrob(int chisl, int znam)
    : chislitel(chisl), znamenatel(znam) {
    if (znamenatel == 0) {
        throw invalid_argument("Oshibka: vveden 0 v znamenatel");
    }

    Sokratit();

    int absChisl = (chislitel < 0) ? -chislitel : chislitel;
    if (absChisl >= znamenatel) {
        cout << "Vnimanie: drob ";
        Pechat();
        cout << " ne yavlyaetsya pravilnoy (|chislitel| >= znamenatel)" << endl;
    }
}

PravilnayaDrob::PravilnayaDrob(const PravilnayaDrob& other)
    : chislitel(other.chislitel), znamenatel(other.znamenatel) {
}

int PravilnayaDrob::getChislitel() const {
    return chislitel;
}

int PravilnayaDrob::getZnamenatel() const {
    return znamenatel;
}

PravilnayaDrob PravilnayaDrob::Slozhenie(const PravilnayaDrob& other) const {
    int novChisl = chislitel * other.znamenatel + other.chislitel * znamenatel;
    int novZnam = znamenatel * other.znamenatel;
    return PravilnayaDrob(novChisl, novZnam);
}

PravilnayaDrob PravilnayaDrob::Umnozhenie(const PravilnayaDrob& other) const {
    int novChisl = chislitel * other.chislitel;
    int novZnam = znamenatel * other.znamenatel;
    return PravilnayaDrob(novChisl, novZnam);
}

PravilnayaDrob PravilnayaDrob::Delenie(const PravilnayaDrob& other) const {
    if (other.chislitel == 0) {
        throw invalid_argument("Oshibka: delenie na nol (chislitel vtoroy drobi raven 0)");
    }
    int novChisl = chislitel * other.znamenatel;
    int novZnam = znamenatel * other.chislitel;
    return PravilnayaDrob(novChisl, novZnam);
}

void PravilnayaDrob::Pechat() const {
    if (chislitel == 0) {
        cout << "0";
        return;
    }
    if (chislitel < 0) {
        cout << "-(" << (-chislitel) << "/" << znamenatel << ")";
    } else {
        cout << chislitel << "/" << znamenatel;
    }
}