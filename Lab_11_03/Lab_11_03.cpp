#include <iostream>
#include "fileutils.h"

using namespace std;

int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    int menu;
    do {
        cout << "\nMenu:\n";
        cout << "[1] Create file and enter products\n";
        cout << "[2] Display products\n";
        cout << "[3] Add new product\n";
        cout << "[4] Search product by name\n";
        cout << "[0] Exit\n";
        cout << "Choose an option: ";
        cin >> menu;

        switch (menu) {
        case 1:
            if (CreateFile(filename)) cout << "File created successfully.\n";
            else cout << "Error creating file.\n";
            break;
        case 2:
            DisplayFile(filename);
            break;
        case 3:
            if (AppendProduct(filename)) cout << "Product added successfully.\n";
            else cout << "Error opening file.\n";
            break;
        case 4: {
            cin.ignore();
            string name;
            cout << "Enter product name to search: ";
            getline(cin, name);
            FindProductByName(filename, name);
            break;
        }
        case 0: break;
        default:
            cout << "Invalid option!\n";
        }
    } while (menu != 0);

    return 0;
}
