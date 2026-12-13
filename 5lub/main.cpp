#include <iostream>
#include <fstream>
#include <string>
#include <clocale>

using namespace std;

void trimCR(string& line) {
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
}

void VyvestiFayl(const string& filePath, const string& fileLabel) {
    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "Не могу открыть файл." << endl;
        return;
    }

    cout << "Содержимое файла (" << fileLabel << ")--- " << filePath << endl;
    string line;
    bool pustoy = true;

    while (getline(file, line)) {
        trimCR(line);
        cout << line << endl;
        pustoy = false;
    }

    if (pustoy) {
        cout << "Файл пустой" << endl;
    }
    file.close();
}

bool EtoPalindrom(const string& str) {
    size_t left = 0;
    size_t right = str.length();
    while (left < right) {
        --right;
        if (str[left] != str[right]) {
            return false;
        }
        ++left;
    }
    return true;
}

bool OdinaKovieSimvoli(const string& str) {
    if (str.empty()) return false;
    char first = str[0];
    for (size_t i = 1; i < str.length(); ++i) {
        if (str[i] != first) {
            return false;
        }
    }
    return true;
}

int main() {
    setlocale(LC_ALL, "");

    string ishodput, vihodput1, vihodput2;
    cout << "Введите путь для исходного файла: ";
    getline(cin, ishodput);
    ifstream inputFile(ishodput);
    if (!inputFile.is_open()) {
        cout << "Не могу открыть файл." << endl;
        return 1;
    }

    cout << "Введите 1, если хотите посмотреть содержимое исходного файла, что-то другое — чтобы продолжить\n";
    string chtoto;
    getline(cin, chtoto);
    if (chtoto == "1") VyvestiFayl(ishodput, "Исходный файл");

    cout << "Введите путь для выходного файла (палиндромы): ";
    getline(cin, vihodput1);
    cout << "Введите путь для выходного файла (одинаковые символы): ";
    getline(cin, vihodput2);

    ofstream outFile1(vihodput1, ios::out | ios::trunc);
    ofstream outFile2(vihodput2, ios::out | ios::trunc);
    if (!outFile1.is_open() || !outFile2.is_open()) {
        cout << "Не могу создать файлы" << endl;
        inputFile.close();
        return 1;
    }

    string linia;
    while (getline(inputFile, linia)) {
        trimCR(linia);
        if (EtoPalindrom(linia)) {
            outFile1 << linia << endl;
        }
        if (OdinaKovieSimvoli(linia)) {
            outFile2 << linia << endl;
        }
    }

    inputFile.close();
    outFile1.close();
    outFile2.close();

    while (true) {
        cout << "Введите 1, чтобы посмотреть выходной файл 1 (палиндромы), 2 — выходной файл 2 (одинаковые символы), что-то другое — чтобы завершить\n";
        string chtoto1;
        getline(cin, chtoto1);
        if (chtoto1 == "1") VyvestiFayl(vihodput1, "выходной файл 1 (палиндромы)");
        else if (chtoto1 == "2") VyvestiFayl(vihodput2, "выходной файл 2 (одинаковые символы)");
        else break;
    }

    cout << "Всё сделано" << endl;
    return 0;
}