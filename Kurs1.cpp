#include <iostream>
#include <clocale>
using namespace std;
#include "Laba1.h"
#include "Laba2.h"
#include "Laba3.h"
#include "Laba4.h"

int main() {
	setlocale(LC_ALL, "");
	int choice;
	while (true) {
		cout << "Введите номер лабораторной работы от 1 до 4:\n";
		cin >> choice;
		switch (choice) {
		case 1:
			system("cls");
			Laba1();
			system("cls");
			break;
		case 2:
			system("cls");
			Laba2();
			system("cls");
			break;
		case 3:
			system("cls");
			Laba3();
			system("cls");
			break;
		case 4:
			system("cls");
			Laba4();
			system("cls");
			break;
		case 0:
			return 0;
			break;
		}
	}
	return 0;


}