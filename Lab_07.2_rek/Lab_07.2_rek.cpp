// Lab_7_2_it.cpp
// Лука Єлизавета
// Лабораторна робота №7.2 рек
// Опрацювання багатовимірних масивів ітераційними способами.
// Варіант 17

#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
using namespace std;

void createRow(int** a, const int rowNo, const int n, const int Low, const int High, int colNo);
void createRows(int** a, const int k, const int n, const int Low, const int High, int rowNo);
void printRow(int** a, const int rowNo, const int n, int colNo);
void printRows(int** a, const int k, const int n, int rowNo);
int findMaxCol(int* row, int n, int col, int maxCol);
int findMinCol(int* row, int n, int col, int minCol);
void swapMaxMin(int** a, int k, int n, int rowNo);

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    wcout.imbue(locale(".UTF8"));

    srand((unsigned)time(NULL));

    int k, n;
    wcout << L"Введіть кількість рядків k = ";
    wcin >> k;
    wcout << L"Введіть кількість стовпців n = ";
    wcin >> n;

    int Low = -25, High = 25;

    // Створення матриці
    int** a = new int* [k];
    for (int i = 0; i < k; i++)
        a[i] = new int[n];

    // Рекурсивне формування матриці
    createRows(a, k, n, Low, High, 0);

    wcout << L"\nПочаткова матриця:\n";
    printRows(a, k, n, 0);

    // Рекурсивний обмін max парного рядка з min попереднього непарного
    swapMaxMin(a, k, n, 1); // починаємо з 1-го парного рядка

    wcout << L"\nМодифікована матриця:\n";
    printRows(a, k, n, 0);

    // Звільнення пам’яті
    for (int i = 0; i < k; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// Рекурсивне створення одного рядка матриці
void createRow(int** a, const int rowNo, const int n, const int Low, const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1)
        createRow(a, rowNo, n, Low, High, colNo + 1);
}

// Рекурсивне створення всіх рядків матриці
void createRows(int** a, const int k, const int n, const int Low, const int High, int rowNo)
{
    createRow(a, rowNo, n, Low, High, 0);
    if (rowNo < k - 1)
        createRows(a, k, n, Low, High, rowNo + 1);
}

// Рекурсивне виведення одного рядка матриці
void printRow(int** a, const int rowNo, const int n, int colNo)
{
    wcout << setw(5) << a[rowNo][colNo];
    if (colNo < n - 1)
        printRow(a, rowNo, n, colNo + 1);
    else
        wcout << endl;
}

// Рекурсивне виведення всіх рядків матриці
void printRows(int** a, const int k, const int n, int rowNo)
{
    printRow(a, rowNo, n, 0);
    if (rowNo < k - 1)
        printRows(a, k, n, rowNo + 1);
}

// Рекурсивний пошук індексу максимального елемента в рядку
int findMaxCol(int* row, int n, int col, int maxCol)
{
    if (col >= n) return maxCol;

    if (row[col] > row[maxCol])
        maxCol = col;

    return findMaxCol(row, n, col + 1, maxCol);
}

// Рекурсивний пошук індексу мінімального елемента в рядку
int findMinCol(int* row, int n, int col, int minCol)
{
    if (col >= n) return minCol;

    if (row[col] < row[minCol])
        minCol = col;

    return findMinCol(row, n, col + 1, minCol);
}

// Рекурсивний обмін max парного рядка з min попереднього непарного
void swapMaxMin(int** a, int k, int n, int rowNo)
{
    if (rowNo >= k) return; // кінець рекурсії

    int evenRow = rowNo;     // парний рядок
    int oddRow = rowNo - 1;  // попередній непарний рядок

    // рекурсивний пошук max елемента у парному рядку
    int maxCol = findMaxCol(a[evenRow], n, 0, 0);

    // рекурсивний пошук min елемента у непарному рядку
    int minCol = findMinCol(a[oddRow], n, 0, 0);

    // обмін максимального і мінімального елементів
    int temp = a[evenRow][maxCol];
    a[evenRow][maxCol] = a[oddRow][minCol];
    a[oddRow][minCol] = temp;

    swapMaxMin(a, k, n, rowNo + 2);
}