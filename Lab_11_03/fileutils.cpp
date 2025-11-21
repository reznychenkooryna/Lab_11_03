#include "fileutils.h"
#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

// Створення файлу і введення товарів
bool CreateFile(const string& filename) {
    ofstream fout(filename);
    if (!fout.is_open()) return false;

    char ch;
    do {
        Product p;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очищення буфера
        cout << "Enter product name: "; getline(cin, p.name);
        cout << "Enter shop name: "; getline(cin, p.shop);

        do {
            cout << "Enter cost (UAH): "; cin >> p.cost;
            if (p.cost < 0) cout << "Cost cannot be negative!" << endl;
        } while (p.cost < 0);

        fout << p.name << ";" << p.shop << ";" << p.cost << endl;
        cout << "Add another product? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    fout.close();
    return true;
}

// Вивід файлу на екран
void DisplayFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Cannot open file!" << endl;
        return;
    }

    string line;
    while (getline(fin, line)) {
        size_t pos1 = line.find(';');
        size_t pos2 = line.rfind(';');
        if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) continue;

        string name = line.substr(0, pos1);
        string shop = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string cost = line.substr(pos2 + 1);

        cout << "Product: " << name
            << " | Shop: " << shop
            << " | Cost: " << cost << " UAH" << endl;
    }
    fin.close();
}

// Додавання одного товару в кінець файлу
bool AppendProduct(const string& filename) {
    ofstream fout(filename, ios::app);
    if (!fout.is_open()) return false;

    Product p;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очищення буфера
    cout << "Enter product name: "; getline(cin, p.name);
    cout << "Enter shop name: "; getline(cin, p.shop);

    do {
        cout << "Enter cost (UAH): "; cin >> p.cost;
        if (p.cost < 0) cout << "Cost cannot be negative!" << endl;
    } while (p.cost < 0);

    fout << p.name << ";" << p.shop << ";" << p.cost << endl;
    fout.close();
    return true;
}

// Пошук товару за назвою
bool FindProductByName(const string& filename, const string& productName) {
    ifstream fin(filename);
    if (!fin.is_open()) return false;

    string line;
    bool found = false;
    while (getline(fin, line)) {
        size_t pos1 = line.find(';');
        size_t pos2 = line.rfind(';');
        if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) continue;

        string name = line.substr(0, pos1);
        if (name == productName) {
            string shop = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string cost = line.substr(pos2 + 1);

            cout << "Product found: " << name
                << " | Shop: " << shop
                << " | Cost: " << cost << " UAH" << endl;
            found = true;
        }
    }

    if (!found) cout << "Product not found!" << endl;
    fin.close();
    return found;
}
