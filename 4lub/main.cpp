#include <iostream>
#include <algorithm>

char* _itoa(int value, char* string, int radix) {

    int i = 0;
    bool negative = false;
    unsigned int absValue = 0;

    if (value < 0) {
        negative = true;
        absValue = -value;
    } else {
        absValue = value;
    }


 do {
        int remainder = absValue % radix;
        if (remainder > 9) {
            string[i++] = (remainder - 10) + 'A';
        } else {
            string[i++] = remainder + '0';
        }
        absValue /= radix;
    } while (absValue > 0);

    if (negative) {
        string[i++] = '-';
    }

    string[i] = '\0';

    for (int left = 0, right = i - 1; left < right; ++left, --right) {
        std::swap(string[left], string[right]);
    }
    return string;
}

bool MaxWord(char* text, char* res) {
    int maxUnique = -1;
    char* start = nullptr;
    int maxLenght = 0;
    int i = 0;

    while (text[i] != '\0') {
        while (text[i] == ' ') {
            ++i;
        }

        int wordLen = 0;
        while (text[i + wordLen] != '\0' && text[i + wordLen] != ' ') {
            ++wordLen;
        }

        int uniqueSimbol = 0;
        for (int j = 0; j < wordLen; ++j) {
            bool see = false;
            for (int p = 0; p < j; ++p) {
                if (text[i + p] == text[i + j]) {
                    see = true;
                    break;
                }
            }
            if (!see) {
                ++uniqueSimbol;
            }
        }
        i += wordLen;

        if (wordLen > 0 && uniqueSimbol >= maxUnique) {
            maxUnique = uniqueSimbol;
            start = &text[i - wordLen];
            maxLenght = wordLen;
        }
    }

    if (maxLenght == 0) {
        return false;
    }

    for (int k = 0; k < maxLenght; ++k) {
        res[k] = start[k];
    }
    res[maxLenght] = '\0';
    return true;
}

int main() {
    int value;
    int radix;
    char array[100];

    std::cout << "Введите целое число " << std::endl;
    std::cin >> value;

    std::cout << "Введите основание системы счисления(от 2 до 36) " << std::endl;
    std::cin >> radix;

    if (radix < 2 || radix > 36) {
        std::cout << "Неверное основание" << std::endl;
        return 0;
    }

    char* res1 = _itoa(value, array, radix);
    if (res1 != nullptr) {
        std::cout << "Результат--    " << res1 << std::endl;
    }

    while (std::cin.peek() != EOF && std::cin.peek() != '\n') {
        std::cin.get();
    }
    if (std::cin.peek() == '\n') {
        std::cin.get();
    }

    char text[302];
    char bestWord[302];

    std::cout << "Введите строку (до 300 символов)" << std::endl;
    std::cin.getline(text, 302);

    if (MaxWord(text, bestWord)) {
        std::cout << "Результат--     " << bestWord << std::endl;
    } else {
        std::cout << "Слов нет" << std::endl;
    }

    return 0;
}
