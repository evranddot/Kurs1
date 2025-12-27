#include <iostream>
#include <fstream>
#include <windows.h>


//iT`s sEconD            nUMber,,,,,       but  nOt THE     last...    yeah.
//выше представлен пример строки, которую можно ввести для проверки программы.

using namespace std;
int const strLen = 550;
char newStr[strLen];

int length(char* str)
{
	int i = 0, counter = 0;
	while (str[i] != '\0')
	{
		counter++;
		i++;
	}
	return counter;
}

void fileInput(char* str)
{
	ofstream out;
	out.open("INPUT.txt");
	if (out.is_open()) {
		out << "iT`s sEconD            nUMber,,,,,       but  nOt THE     last...   Yeph.\n";
	}
	out.close();
	ifstream input("INPUT.txt");
	if (!input.is_open())
	{
		std::cerr << "Ошибка открытия файла!" << std::endl;
	}
	input.getline(str, strLen);
	input.close();
}

void writeStr(char* str) {

	//int number;
	cout << "Введите строку\n";
	//cin >> number;
	cin.ignore();
	cin.getline(str, strLen);
	/*if (number == 1) {
		cin.ignore();
		cin.getline(str, strLen);
	}
	if (number == 2) {
		fileInput(str);
	}*/

}

void removeSpaces(char* str) {
	int j = 0;
	bool spaceFlag = false;

	for (int i = 0; str[i] != '\0'; i++) {
		if (str[i] != ' ') {
			newStr[j] = str[i];
			j++;
			spaceFlag = false;
		}
		else if (!spaceFlag) {
			newStr[j] = ' ';
			j++;
			spaceFlag = true;
		}
	}

	newStr[j] = '\0';
	for (int i = 0; i <= j; i++) {
		str[i] = newStr[i];
	}

}

void removeSigns(char* str) {

	int j = 0;
	char last = '\0';

	for (int i = 0; str[i] != '\0'; i++) {
		char z = str[i];
		bool isSign = (z == '.' || z == '?' || z == ',' || z == ';' || z == ':' || z == '!');

		if (!isSign) {
			newStr[j] = z;
			j++;
			last = z;
		}
		else if (isSign && str[i] == '.' && str[i + 1] == '.' && str[i + 2] == '.') {
			newStr[j] = '.';
			newStr[j + 1] = '.';
			newStr[j + 2] = '.';
			j += 3;
			i += 2;
			last = '.';
		}

		else {
			if (last != z) {
				newStr[j] = z;
				j++;
				last = z;
			}
		}

	}
	newStr[j] = '\0';
	for (int i = 0; i <= j; i++) {
		str[i] = newStr[i];
	}

}

void registr(char* str) {
	bool newString = true;

	for (int i = 0; str[i] != '\0'; i++) {
		if (newString && str[i] >= 'a' && str[i] <= 'z') {
			str[i] = str[i] - 32;
			newString = false;
		}
		else if (!newString && str[i] >= 'A' && str[i] <= 'Z') {
			str[i] = str[i] + 32;
		}

		if (str[i] == '.') {
			newString = true;
		}
		if (str[i] == '.' && str[i + 1] == '.' && str[i + 2] == '.') {
			newString = true;
			i += 2;
		}
	}
}

void reverseStr(char* str) {
	int length = 0;


	for (length = 0; str[length] != '\0'; length++);


	for (int i = 0; i < length / 2; i++) {
		char temp = str[i];
		str[i] = str[length - 1 - i];
		str[length - 1 - i] = temp;
	}

	int wordBegin = 0;
	for (int i = 0; i <= length; i++) {
		if (str[i] == ' ' || str[i] == '\0') {
			int wordEnd = i - 1;
			while (wordBegin < wordEnd) {
				char temp = str[wordBegin];
				str[wordBegin] = str[wordEnd];
				str[wordEnd] = temp;
				wordBegin++;
				wordEnd--;
			}
			wordBegin = i + 1;
		}
	}
}

void wordsLength(char* str) {
	int wordLength = 0;
	int wordCount = 0;
	for (int i = 0; i <= length(str); i++) {
		char symbol = str[i];
		if ((symbol >= 'a' && symbol <= 'z') ||
			(symbol >= 'A' && symbol <= 'Z') ||
			(symbol >= '0' && symbol <= '9')) {
			wordLength++;
		}
		else {
			if (wordLength > 0) {
				wordCount++;
				std::cout << "Слово " << wordCount << ": " << wordLength << " символов\n";
				wordLength = 0;
			}
		}
	}
}

int patternSearch(char* str, char* pattern)
{
	int strLen1 = length(str);
	int patternLen = length(pattern);

	for (int write = 0; str[write + patternLen] != '\0'; write++)
	{
		int i;
		for (i = 0; i < patternLen; i++)
		{
			if (str[write + i] != pattern[i])
			{
				break;
			}
		}
		if (i == patternLen)
		{
			return write + 1;
		}
	}
	return -1;
}

int Laba4()
{
	setlocale(LC_ALL, "Russian");
	int menuNumber;
	char str[strLen];

	do {
		cout << "Введите номер задания:\n 1.Ввести строку и вывести отредактированную строку\n 2.Вывести слова строки в обратном порядке\n 3.Вывести на экран количество символов в каждом слове строки.\n 4.Поиск подстроки в строке\n Или 0, для завршения программы\n";
		cin >> menuNumber;
		if (menuNumber == 1) {
			system("cls");

			writeStr(str);
			removeSpaces(str);
			removeSigns(str);
			registr(str);

			cout << "\nОтредактированная строка выглядит так:\n";
			cout << str << "\n\n";
		}

		if (menuNumber == 2) {
			system("cls");
			reverseStr(str);

			char strCopy[strLen];
			for (int i = 0; str[i] != '\0'; i++) {
				strCopy[i] = str[i];
			}
			strCopy[length(str)] = '\0';

			cout << "Строка в обратном порядке:\n" << strCopy << "\n\n";
		}

		if (menuNumber == 3) {
			system("cls");

			removeSpaces(str);
			removeSigns(str);
			registr(str);

			wordsLength(str);
			cout << str << "\n\n";

		}
		if (menuNumber == 4) {
			system("cls");
			cout << "Строка:  " << str << "\n\n";
			char pattern[strLen];
			cout << "Введите подстроку, которую хотите найти\n";
			cin >> pattern;
			cout << "Номер позиции, с которой начинается подстрока: " << patternSearch(str, pattern) << endl;
		}

		if (menuNumber > 5 || menuNumber < 0) {
			cout << "Технические шоколадки, наверное такого номера нет,\nПопытайтесь еще\n\n";
		}

	} while (menuNumber != 0);
}

