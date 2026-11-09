#include <iostream>
#include <string>
#include <chrono>

using namespace std;

// Задача 1: Факториал
long long factorial(int n) {
    if (n <= 1) return 1;       // базовый случай
    return n * factorial(n - 1); // шаг рекурсии
}

// Задача 2: Числа Фибоначчи
int fibonacci(int n) {
    if (n <= 1) return n;       // базовый случай
    return fibonacci(n - 1) + fibonacci(n - 2); // шаг рекурсии
}

// Задача 3: Переворот строки
void reverseString(string& str, int start, int end) {
    if (start >= end) return;   // базовый случай
    swap(str[start], str[end]);
    reverseString(str, start + 1, end - 1); // шаг рекурсии
}

// Задача 4: Проверка палиндрома
bool isPalindrome(const string& str, int start, int end) {
    if (start >= end) return true; // базовый случай
    if (str[start] != str[end]) return false;
    return isPalindrome(str, start + 1, end - 1); // шаг рекурсии
}

// Пузырьковая сортировка
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // оптимизация
    }
}

// Сортировка вставками
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Сортировка выбором
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            swap(arr[i], arr[minIndex]);
        }
    }
}

// Вспомогательная функция для замера времени
long long measureTime(void (*sortFunc)(int[], int), int arr[], int n) {
    int* copy = new int[n];
    for (int i = 0; i < n; ++i) copy[i] = arr[i];

    auto start = chrono::high_resolution_clock::now();
    sortFunc(copy, n);
    auto end = chrono::high_resolution_clock::now();

    delete[] copy;
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "1. Факториал 5: " << factorial(5) << endl;

    cout << "2. Фибоначчи 10: " << fibonacci(10) << endl;

    string s1 = "hello";
    reverseString(s1, 0, s1.length() - 1);
    cout << "3. Переворот 'hello': " << s1 << endl;

    string s2 = "radar";
    cout << "4. Палиндром 'radar': " << (isPalindrome(s2, 0, s2.length() - 1) ? "да" : "нет") << endl;

    cout << "\nСравнение сортировок (обратный порядок):" << endl;
    const int N = 10000;
    int* arr = new int[N];

    // заполняем в обратном порядке
    for (int i = 0; i < N; ++i) arr[i] = N - i;

    cout << "Пузырьковая: " << measureTime(bubbleSort, arr, N) << " мкс" << endl;
    cout << "Вставками:  " << measureTime(insertionSort, arr, N) << " мкс" << endl;
    cout << "Выбором:    " << measureTime(selectionSort, arr, N) << " мкс" << endl;

    delete[] arr;
    return 0;
}