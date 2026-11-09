#include <iostream>
#include <chrono>
#include <cstdlib>
#include <omp.h> // библиотека для параллельных вычислений

using namespace std;

// Быстрая сортировка (обычная)
int partition(int arr[], int low, int high) {
    int pivot = arr[high];      // опорный элемент
    int i = low - 1;            // индекс для меньших
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;               // позиция опорного
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);    // левая часть
        quickSort(arr, pi + 1, high);   // правая часть
    }
}

// Параллельная быстрая сортировка (OpenMP)
void quickSortParallel(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        // Параллельно сортируем левую и правую части
#pragma omp parallel sections
        {
#pragma omp section
            {
                quickSortParallel(arr, low, pi - 1);
            }
#pragma omp section
            {
                quickSortParallel(arr, pi + 1, high);
            }
        }
    }
}

// Сортировка слиянием
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        }
        else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Пирамидальная сортировка
void heapify(int arr[], int n, int i) {
    int largest = i;            // корень
    int left = 2 * i + 1;       // левый
    int right = 2 * i + 2;      // правый

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest); // рекурсивно
    }
}

void heapSort(int arr[], int n) {
    // Построение кучи
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, n, i);
    }

    // Извлечение элементов
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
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

// Замер для быстрой сортировки (принимает границы)
long long measureQuick(int arr[], int n, bool parallel) {
    int* copy = new int[n];
    for (int i = 0; i < n; ++i) copy[i] = arr[i];

    auto start = chrono::high_resolution_clock::now();
    if (parallel) {
        quickSortParallel(copy, 0, n - 1);
    }
    else {
        quickSort(copy, 0, n - 1);
    }
    auto end = chrono::high_resolution_clock::now();

    delete[] copy;
    return chrono::duration_cast<chrono::microseconds>(end - start).count();
}

int main() {
    setlocale(LC_ALL, "ru");

    const int N = 50000;
    int* arr = new int[N];

    // Заполняем случайными числами
    for (int i = 0; i < N; ++i) {
        arr[i] = rand() % N;
    }

    cout << "Сравнение производительности (N = " << N << "):" << endl;

    cout << "Быстрая (обычная):    " << measureQuick(arr, N, false) << " мкс" << endl;
    cout << "Быстрая (OpenMP):     " << measureQuick(arr, N, true) << " мкс" << endl;

    // Для остальных оборачиваем в лямбды (или делаем перегрузки)
    cout << "Сортировка слиянием:  " << measureTime([](int a[], int n) { mergeSort(a, 0, n - 1); }, arr, N) << " мкс" << endl;
    cout << "Пирамидальная:        " << measureTime(heapSort, arr, N) << " мкс" << endl;

    delete[] arr;
    return 0;
}