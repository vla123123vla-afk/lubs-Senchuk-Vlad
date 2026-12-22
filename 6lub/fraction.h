#ifndef DROB_H
#define DROB_H

class PravilnayaDrob {
private:
    int chislitel;
    int znamenatel;
    void Sokratit();

public:
    PravilnayaDrob() = delete;
    PravilnayaDrob(int chisl, int znam);
    PravilnayaDrob(const PravilnayaDrob& other);
    int getChislitel() const;
    int getZnamenatel() const;

    // Арифметические операции
    PravilnayaDrob Slozhenie(const PravilnayaDrob& other) const;
    PravilnayaDrob Umnozhenie(const PravilnayaDrob& other) const;
    PravilnayaDrob Delenie(const PravilnayaDrob& other) const;

    // Вывод дроби на экран
    void Pechat() const;
};

#endif