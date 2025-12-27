#include <iostream>
#include <iomanip>
#include <Windows.h>

using namespace std;

int const minOfArr = 1;
int const arrLength = 6;
int arr[arrLength];
int const maxOfArr = arrLength * arrLength;


void writeArr3(int* arr, int n);
void printArr3(int* arr, int n);

void multiplusArr(int* arr, int n);
void minusArr(int* arr, int n);
void plusArr(int* arr, int n);
void divideArr(int* arr, int n);
void numberFour(int* arr, int n);

void bubbleSort1(int* arr, int n);

void spiralOutput(int* arr, const int n);
void snakeOutput(int* arr, const int n);

void swapCircle(int* arr, const int n);
void swapCross(int* arr, const int n);
void swapVertical(int* arr, const int n);
void swapHorizontal(int* arr, const int n);

void swapArr(int* arr, int* newArr, int n) {
    int arrLength = n * n;
    for (int i = 0; i <= arrLength; ++i)
    {
        newArr[i] = arr[i];
    }
}

int Laba3() {

    setlocale(LC_ALL, "Russian");

    int menuNumber;

    int arr[arrLength][arrLength];
    int n = sizeof(arr) / sizeof(*arr);
    int m = sizeof(*arr) / sizeof(**arr);
    int* end = *arr + n * m - 1;
    int arr1[arrLength];

    do {
        cout << "Введите номер задания от 1 до 5 или 0, чтобы завершить программу: ";
        cin >> menuNumber;

        if (menuNumber == 1) {
            system("cls");
            cout << "Задание 1:" << endl;

            writeArr3(*arr, arrLength);

            HANDLE hStdout;
            COORD destCoord;
            hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
            spiralOutput(*arr, n);
            snakeOutput(*arr, n);
            destCoord.Y = 30;
            destCoord.X = 0;
            SetConsoleCursorPosition(hStdout, destCoord);
            int k;

            cout << "Нажмите 0, чтобы продолжить:" << endl;
            cin >> k;
            if (k >= 0 && k < 10) {
                system("cls");
            }
        }

        if (menuNumber == 2) {
            system("cls");
            cout << "Задание 2:" << endl;

            int newArr[arrLength], newArr1[arrLength], newArr2[arrLength];

            writeArr3(*arr, arrLength);

            cout << "Массив:\n";
            printArr3(*arr, arrLength);

            swapArr(*arr, newArr, arrLength);
            swapArr(*arr, newArr1, arrLength);
            swapArr(*arr, newArr2, arrLength);
            Sleep(1000);

            cout << "Круговая перестановка:\n";
            swapCircle(*arr, arrLength);
            Sleep(1000);

            cout << "\nПерестановка накрест:\n";
            swapCross(newArr, arrLength);
            Sleep(1000);

            cout << "\nВертикальная перестановка:\n";
            swapVertical(newArr1, arrLength);
            Sleep(1000);

            cout << "\nГоризонтальная перестановка:\n";
            swapHorizontal(newArr2, arrLength);

            int k;
            cout << "\nНажмите 0, чтобы продолжить:" << endl;
            cin >> k;
            if (k >= 0 && k < 10) {
                system("cls");
            }
        }

        if (menuNumber == 3) {
            system("cls");
            cout << "Задание 3:" << endl;
            int bubbleArr[arrLength * arrLength];

            writeArr3(arr1, arrLength);

            cout << "Массив выглядит так:" << endl;

            printArr3(arr1, arrLength);

            swapArr(arr1, bubbleArr, arrLength);

            bubbleSort1(bubbleArr, arrLength);

            Sleep(500);
            cout << '\n' << "Массив, отсортированный с помощью BubbleSort выглядит так: " << '\n';

            printArr3(bubbleArr, arrLength);

            int k;
            cout << "\nНажмите 0, чтобы продолжить:" << endl;
            cin >> k;
            if (k >= 0 && k < 10) {
                system("cls");
            }
        }

        if (menuNumber == 4) {
            system("cls");
            cout << "Задание 4:" << endl;

            writeArr3(arr1, arrLength);

            cout << "Массив выглядит так:\n";
            printArr3(arr1, arrLength);

            numberFour(arr1, arrLength);

            int k;
            cout << "\nНажмите 0, чтобы продолжить:" << endl;
            cin >> k;
            if (k >= 0 && k < 10) {
                system("cls");
            }
        }

        if (menuNumber == 5) {
            system("cls");
            cout << "ИДЗ:" << '\n';
            int arri1[arrLength], arri2[arrLength];

            writeArr3(arri1, arrLength);
            writeArr3(arri2, arrLength);

            cout << "Первая матрица:\n";
            printArr3(arri1, arrLength);
            Sleep(1000);

            cout << "Вторая матрица:\n";
            printArr3(arri2, arrLength);
            Sleep(1000);

            cout << "Разница первой и второй матриц:\n";
            for (int i = 0; i < arrLength * arrLength; i++) {
                int k = arri1[i] - arri2[i];
                cout << "  " << k << '\t';
                if ((i + 1) % arrLength == 0 && i != 0) {
                    cout << endl;
                }
            }
            cout << '\n';

            int k;
            cout << "Нажмите 0, чтобы продолжить:" << endl;
            cin >> k;
            if (k >= 0 && k < 10) {
                system("cls");
            }

        }

        if (menuNumber > 5 || menuNumber < 0) {
            cout << "Технические шоколадки, наверное такого номера нет,\nПопытайтесь еще\n\n";
        }

    } while (menuNumber != 0);

    return 0;
}

void multiplusArr(int* arr, int n) {

    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    cout << "Введите число с которым хотите сделать операцию ";


    float h;
    cin >> h;
    cout << "После операции массив выглядит так:\n";

    for (int* i = start; i < end; i++) {
        float y = *i * h;
        if (0 < y <= 9) {
            cout << "   " << y << '\t';
        }
        if ((99 >= y >= 10) && (0 >= y >= -9)) {
            cout << "  " << y << '\t';
        }
        if ((-100 < y <= -10) && (y >= 100)) {
            cout << ' ' << y << '\t';
        }
        if (y <= -100) {
            cout << y << '\t';
        }
        if ((i - start + 1) % n == 0) {
            cout << endl;
        }
    }
}

void minusArr(int* arr, int n) {

    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    cout << "Введите число с которым хотите сделать операцию ";

    float h;
    cin >> h;
    cout << "После операции массив выглядит так:\n";

    for (int* i = start; i < end; i++) {
        float y = (*i - h);
        cout << y << '\t';
        if ((i - start + 1) % n == 0) {
            cout << endl;
        }
    }
}

void plusArr(int* arr, int n) {

    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    cout << "Введите число с которым хотите сделать операцию ";

    float h;
    cin >> h;

    cout << "После операции массив выглядит так:\n";

    for (int* i = start; i < end; i++) {
        float y = *i + h;
        if (0 <= y <= 9) {
            cout << "   " << y << '\t';
        }
        if ((99 >= y >= 10) && (0 >= y >= -9)) {
            cout << "  " << y << '\t';
        }
        if ((-100 < y <= -10) && (y >= 100)) {
            cout << ' ' << y << '\t';
        }
        if (y <= -100) {
            cout << y << '\t';
        }
        if ((i - start + 1) % n == 0) {
            cout << endl;
        }
    }
}

void divideArr(int* arr, int n) {

    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    cout << "Введите число с которым хотите сделать операцию ";

    float h;
    cin >> h;

    cout << "После операции массив выглядит так:\n";

    for (int* i = start; i < end; i++) {
        if (h == 0) {
            cout << "Некорректный ввод\n";
            break;
        }
        float y = *i / h;
        if (0 < y <= 9) {
            cout << "   " << y << '\t';
        }
        if ((99 >= y >= 10) && (0 >= y >= -9)) {
            cout << "  " << y << '\t';
        }
        if ((-100 < y <= -10) && (y >= 100)) {
            cout << ' ' << y << '\t';
        }
        if (y <= -100) {
            cout << y << '\t';
        }
        if ((i - start + 1) % n == 0) {
            cout << endl;
        }
    }
}

void numberFour(int* arr, int n) {
    char g;
    cout << "Введите операцию над массивом ";
    cin >> g;
    switch (g) {
    case ('*'):
        multiplusArr(arr, n);
        break;
    case ('-'):
        minusArr(arr, n);
        break;
    case ('+'):
        plusArr(arr, n);
        break;
    case ('/'):
        divideArr(arr, n);
        break;

    }
}

void writeArr3(int* arr, int n) {
    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    for (int* i = start; i < end; i++) {
        *i = rand() % (maxOfArr - minOfArr + 1) + minOfArr;
    }
}

void printArr3(int* arr, int n) {
    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    for (int* i = start; i < end; i++) {
        if (*i > 0 && *i <= 9) {
            cout << "   " << *i << '\t';
        }
        if (*i >= 10) {
            cout << "  " << *i << '\t';
        }
        if (*i <= -10) {
            cout << ' ' << *i << '\t';
        }
        if (*i < 0 && *i >= -9) {
            cout << "  " << *i << '\t';
        }
        if ((i - start + 1) % n == 0) {
            cout << endl;
        }
    }
    cout << '\n';
}

void bubbleSort1(int* arr, int n) {
    int arrLength = n * n;
    int* start = arr;
    int* end = arr + arrLength;
    for (int* i = start; i < end; i++) {
        for (int* j = start; j < end - 1; j++) {
            if (*j > *(j + 1))
                swap(*j, *(j + 1));
        }
    }
}

void spiralOutput(int* arr, const int n) {
    HANDLE hStdout;
    COORD destCoord;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int c = 0; c < n / 2; c++) {

        for (int i = 0; i < n - 2 * c; i++) {
            destCoord.Y = c + 3;
            destCoord.X = (c + i) * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + c * n + c + i) << '\r';
            cout.flush();
            Sleep(100);
        }

        for (int i = 0; i < n - 2 * c - 1; i++) {
            destCoord.Y = c + 1 + i + 3;
            destCoord.X = (n - 1 - c) * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + (c + 2 + i) * n - 1 - c) << '\r';
            cout.flush();
            Sleep(100);
        }

        for (int i = 0; i < n - 2 * c - 1; i++) {
            destCoord.Y = n - 1 - c + 3;
            destCoord.X = (n - 2 - c - i) * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + n * (n - c) - 2 - c - i) << '\r';
            cout.flush();
            Sleep(100);
        }

        for (int i = 0; i < n - 2 * c - 2; i++) {
            destCoord.Y = n - 2 - i - c + 3;
            destCoord.X = c * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + n * (n - 2 - i - c) + c) << '\r';
            cout.flush();
            Sleep(100);
        }
    }
    destCoord.Y = n + 1;
    destCoord.X = 0;
    SetConsoleCursorPosition(hStdout, destCoord);
}

void snakeOutput(int* arr, const int n) {
    int c = 0;
    HANDLE hStdout;
    COORD destCoord;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    for (int j = 0; j < n / 2; j++) {
        for (int i = 0; i < n; i++) {
            destCoord.Y = i + n + 5;
            destCoord.X = c * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + n * i + c) << '\r';
            cout.flush();
            Sleep(100);
        }
        c++;
        for (int i = n - 1; i >= 0; i--) {
            destCoord.Y = i + n + 5;
            destCoord.X = c * 4 + 40;
            SetConsoleCursorPosition(hStdout, destCoord);
            cout << *(arr + n * i + c) << '\r';
            cout.flush();
            Sleep(100);
        }
        c++;
    }
}

void swapCircle(int* arr, const int n) {
    int countNewLine = 0;
    for (int i = 0; i < (n / 2) * (n / 2); i++) {
        if (i % (n / 2) == 0 && i != 0) {
            countNewLine++;
        }
        int iForFirstPart = i + (n / 2) * countNewLine;
        int firstPartNumber = *(arr + iForFirstPart);

        int iForSecondPart = i + (n / 2) * countNewLine;
        int secondPartNumber = *(arr + iForSecondPart + (n / 2));
        *(arr + iForSecondPart + (n / 2)) = firstPartNumber;

        int iForThirdPart = i + (n / 2) + (n / 2) * n + (n / 2) * countNewLine;
        int thirdPartNumber = *(arr + iForThirdPart);
        *(arr + iForThirdPart) = secondPartNumber;

        int iForFourthPart = i + (n / 2) * n + (n / 2) * countNewLine;
        int fourthPartNumber = *(arr + iForFourthPart);
        *(arr + iForFourthPart) = thirdPartNumber;

        *(arr + iForFirstPart) = fourthPartNumber;

    }
    for (int i = 1; i <= n * n; i++) {
        cout << *(arr + i - 1) << '\t';
        if (i % n == 0) {
            cout << '\n';
        }
        if (i % (n / 2) == 0 && i % n != 0) {
            cout << '\t';
        }
        if (i == n * (n / 2)) {
            cout << '\n';
        }
    }

}

void swapCross(int* arr, const int n) {
    int countNewLine = 0;
    for (int i = 0; i < (n / 2) * (n / 2); i++) {
        if (i % (n / 2) == 0 && i != 0) {
            countNewLine++;
        }
        int iForFirstPart = i + (n / 2) * countNewLine;
        int firstPartNumber = *(arr + iForFirstPart);

        int iForFourthPart = i + (n / 2) * n + (n / 2) * countNewLine;
        int fourthPartNumber = *(arr + iForFourthPart);

        int iForSecondPart = i + (n / 2) * countNewLine;
        int secondPartNumber = *(arr + iForSecondPart + (n / 2));
        *(arr + iForSecondPart + (n / 2)) = fourthPartNumber;

        int iForThirdPart = i + (n / 2) + (n / 2) * n + (n / 2) * countNewLine;
        int thirdPartNumber = *(arr + iForThirdPart);
        *(arr + iForThirdPart) = firstPartNumber;

        *(arr + iForFourthPart) = secondPartNumber;

        *(arr + iForFirstPart) = thirdPartNumber;

    }
    for (int i = 1; i <= n * n; i++)
    {
        cout << *(arr + i - 1) << '\t';
        if (i % n == 0)
        {
            cout << '\n';
        }
        if (i % (n / 2) == 0 && i % n != 0) {
            cout << '\t';
        }
        if (i == n * (n / 2)) {
            cout << '\n';
        }
    }

}

void swapVertical(int* arr, const int n) {
    int countNewLine = 0;
    for (int i = 0; i < (n / 2) * (n / 2); i++) {
        if (i % (n / 2) == 0 && i != 0) {
            countNewLine++;
        }
        int iForFirstPart = i + (n / 2) * countNewLine;
        int firstPartNumber = *(arr + iForFirstPart);

        int iForThirdPart = i + (n / 2) + (n / 2) * n + (n / 2) * countNewLine;
        int thirdPartNumber = *(arr + iForThirdPart);

        int iForFourthPart = i + (n / 2) * n + (n / 2) * countNewLine;
        int fourthPartNumber = *(arr + iForFourthPart);

        int iForSecondPart = i + (n / 2) * countNewLine;
        int secondPartNumber = *(arr + iForSecondPart + (n / 2));
        *(arr + iForSecondPart + (n / 2)) = thirdPartNumber;

        *(arr + iForThirdPart) = secondPartNumber;

        *(arr + iForFourthPart) = firstPartNumber;

        *(arr + iForFirstPart) = fourthPartNumber;

    }
    for (int i = 1; i <= n * n; i++)
    {
        cout << *(arr + i - 1) << '\t';
        if (i % n == 0)
        {
            cout << '\n';
        }
        if (i % (n / 2) == 0 && i % n != 0) {
            cout << '\t';
        }
        if (i == n * (n / 2)) {
            cout << '\n';
        }
    }

}

void swapHorizontal(int* arr, const int n) {
    int countNewLine = 0;
    for (int i = 0; i < (n / 2) * (n / 2); i++) {
        if (i % (n / 2) == 0 && i != 0) {
            countNewLine++;
        }
        int iForFirstPart = i + (n / 2) * countNewLine;
        int firstPartNumber = *(arr + iForFirstPart);

        int iForThirdPart = i + (n / 2) + (n / 2) * n + (n / 2) * countNewLine;
        int thirdPartNumber = *(arr + iForThirdPart);

        int iForFourthPart = i + (n / 2) * n + (n / 2) * countNewLine;
        int fourthPartNumber = *(arr + iForFourthPart);

        int iForSecondPart = i + (n / 2) * countNewLine;
        int secondPartNumber = *(arr + iForSecondPart + (n / 2));
        *(arr + iForSecondPart + (n / 2)) = firstPartNumber;

        *(arr + iForThirdPart) = fourthPartNumber;

        *(arr + iForFourthPart) = thirdPartNumber;

        *(arr + iForFirstPart) = secondPartNumber;

    }
    for (int i = 1; i <= n * n; i++)
    {
        cout << *(arr + i - 1) << '\t';
        if (i % n == 0)
        {
            cout << '\n';
        }
        if (i % (n / 2) == 0 && i % n != 0) {
            cout << '\t';
        }
        if (i == n * (n / 2)) {
            cout << '\n';
        }
    }
}

