#include <iostream>
#include <iomanip>
using namespace std;
int Laba1() {

	int menuNumber;


	do {
		setlocale(0, "");

		cout << "Выберите номер задания\n";
		cin >> menuNumber;

		if (menuNumber == 1) {
			cout << "Задание первое, размерность типов данных\n";
			cout << "Размер данных int: " << sizeof(int) << " байта\n" << "Размер данных short int: " << sizeof(short) << " байта\n";
			cout << "Размер данных long int: " << sizeof(long) << " байта\n" << "Размер данных float: " << sizeof(float) << " байта\n";
			cout << "Размер данных double: " << sizeof(double) << " байт\n" << "Размер данных long double: " << sizeof(long double) << " байт\n";
			cout << "Размер данных char: " << sizeof(char) << " байт\n" << "Размер данных bool: " << sizeof(bool) << " байт\n\n";
		}

		if (menuNumber == 2) {

			cout << "Задание два, представление целого числа в двоичном виде:\n";

			int order = sizeof(int) * 8;
			unsigned int mask = 1 << (order - 1), number;

			cout << "Введите целое число: ";
			cin >> number;
			cout << "Число " << number << " в двоичной записи = ";

			for (int i = 0; i < order; i++) {
				if (number & (mask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if ((i + 1) % 8 == 0) {
					cout << ' ';
				}
			}
			cout << "\n\n";
		}

		if (menuNumber == 3) {
			cout << "Задание три, представление числа типа float в двоичном коде:\n";

			int order = sizeof(float) * 8;
			unsigned int mask = 1 << (order - 1), number;

			union {

				int intNumber;
				float floatNumber;

			};
			cout << "Введите вещественное число: ";
			cin >> floatNumber;
			cout << "Число " << floatNumber << " в двоичной записи = ";

			int order1 = sizeof(int) * 8 - 1;
			for (int i = 0; i < order1; i++) {
				if (intNumber & (mask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if ((i + 1) % 8 == 0) {
					cout << ' ';
				}
			}
			cout << "\n\n";
		}

		if (menuNumber == 4) {
			cout << "Задание четыре:\n";

			union {

				int intNumber2[2];
				double doubleNumber;

			};

			cout << "Введите вещественное число, которое вы хотите представить в двоичном виде: ";
			cin >> doubleNumber;
			cout << "Число " << doubleNumber << " в двоичном виде будет выглядеть так: \n";
			int order2 = sizeof(int) * 8;
			unsigned int mask = 1 << (order2 - 1);
			for (int i = 0; i < 32; i++) {
				if (intNumber2[1] & (mask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if (i == 0 || i == 11) {
					cout << ' ';
				}
			}
			for (int j = 32; j < 64; j++) {
				if (intNumber2[0] & (mask >> j)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
			}


			cout << "\n\n";


		}

		if (menuNumber == 5) {
			cout << "Задание пять:\n";
			int number4;
			int numberOfBit;
			cout << "Введите целое число, которое в котором будет заменён бит: ";
			cin >> number4;
			cout << "Число в двоичной системе выглядит так: \n";
			int order3 = sizeof(int) * 8;
			unsigned int zeroMask = 1 << (order3 - 1);
			for (int i = 0; i < order3; i++) {
				if (number4 & (zeroMask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if (i % 8 == 0) {
					cout << ' ';
				}


			}

			cout << "\nВведите номер бита, который вы хотите заменить: ";
			cin >> numberOfBit;

			int mask5 = 1 << (numberOfBit - 1);
			int newNum = number4 ^ mask5;
			int newOrder = sizeof(int) * 8;
			unsigned int newMask = 1 << (newOrder - 1);

			cout << "\n\n";
			for (int i = 0; i < newOrder; i++) {
				if (newNum & (newMask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if (i % 8 == 0) {
					cout << ' ';
				}

			}
			cout << "\nТеперь число в десятичной системе число выглядит так: " << newNum;
			cout << "\n\n";

		}

		if (menuNumber == 6) {
			cout << "ИДЗ(представление минимальное положительное денормализованное число типа double):\n";

			union {
				unsigned long long intNumber6;
				double doubleNumber6;
			};
			intNumber6 = 1;

			cout << "Минимальное положительное денормализованное число в экспоненциальном формате выглядит так: " << endl;

			cout << doubleNumber6;

			union {

				int intNumber2[2];
				double doubleNumber;

			};

			cout << "Число " << doubleNumber << " в двоичном виде будет выглядеть так: \n";
			int order2 = sizeof(int) * 8;
			unsigned int mask = 1 << (order2);
			for (int i = 0; i < 32; i++) {
				if (intNumber2[1] & (mask >> i)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
				if (i == 0 || i == 11) {
					cout << ' ';
				}
			}
			for (int j = 32; j < 64; j++) {
				if (intNumber2[0] & (mask >> j)) {
					cout << '1';
				}
				else {
					cout << '0';
				}
			}


			cout << "\n\n";



			cout << "\n\n";


		}

		if (menuNumber > 6 || menuNumber < 1) {
			cout << "\nНет такого номера, попробуйте еще раз\n\n";
		}
	} while (menuNumber != 0);
	return 0;
}




/*

cout << "Задание пять:\n";
int number4;
int numberOfBit;
cout << "Введите целое число, которое в котором будет заменён бит: ";
cin >> number4;
cout << "Число в двоичной системе выглядит так: \n";
int order3 = sizeof(int) * 8;
unsigned int zeroMask = 1 << (order3 - 1);
for (int i = 0; i < order3; i++) {
	if (number4 & (zeroMask >> i)) {
		cout << '1';
	}
	else {
		cout << '0';
	}
	if (i % 8 == 0) {
		cout << ' ';
	}


}

cout << "\nВведите номер бита, который вы хотите заменить: ";
cin >> numberOfBit;

int mask5 = 1 << (numberOfBit - 1);
int newNum = number4 ^ mask5;
int newOrder = sizeof(int) * 8;
unsigned int newMask = 1 << (newOrder - 1);

cout << "\n\n";
for (int i = 0; i < newOrder; i++) {
	if (newNum & (newMask >> i)) {
		cout << '1';
	}
	else {
		cout << '0';
	}
	if (i % 8 == 0) {
		cout << ' ';
	}

}
cout << "\nТеперь число в десятичной системе число выглядит так: " << newNum;
cout << "\n\n";

cout << "ИДЗ(представление минимальное положительное денормализованное число типа double):\n";

union {
	unsigned long long intNumber6;
	double doubleNumber6;
};
intNumber6 = 1;

cout << "Минимальное положительное денормализованное число в экспоненциальном формате выглядит так: " << endl;

cout << doubleNumber6;

cout << "\n\n";

return 0;
}*/