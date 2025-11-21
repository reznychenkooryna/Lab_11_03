#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_11_03/Lab_11_03.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
            string testFile = "test_products.txt";

            // 1. Створення файлу
            Assert::IsTrue(CreateFile(testFile), L"File creation failed");

            // 2. Додавання товару
            // Для юніт-тесту зазвичай "імітоване" введення або можна відразу писати функцію AppendProduct із параметрами
            // Тут просто перевіримо, що файл існує після створення
            ifstream fin(testFile);
            Assert::IsTrue(fin.is_open(), L"File does not exist after creation");
            fin.close();

            // 3. Пошук неіснуючого товару
            bool found = FindProductByName(testFile, "NonExistingProduct");
            Assert::IsFalse(found, L"Product should not be found");

            // 4. Пошук існуючого товару (для тесту можна додати рядок вручну)
            ofstream fout(testFile, ios::app);
            fout << "TestProduct;TestShop;123.45" << endl;
            fout.close();

            found = FindProductByName(testFile, "TestProduct");
            Assert::IsTrue(found, L"Product should be found");

            // 5. Очистка тестового файлу
            remove(testFile.c_str());
		}
	};
}
