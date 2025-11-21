#pragma once
#include <string>

// Структура для зберігання даних про товар
struct Product {
    std::string name;
    std::string shop;
    double cost;
};

// Функції для роботи з файлом
bool CreateFile(const std::string& filename);
void DisplayFile(const std::string& filename);
bool AppendProduct(const std::string& filename);
bool FindProductByName(const std::string& filename, const std::string& productName);
