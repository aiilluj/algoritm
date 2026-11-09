#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace chrono;

// Двоичный поиск: первое вхождение элемента
int binarySearchFirst(const int arr[], int n, int target) {
    int left = 0;
    int right = n - 1;
    int result = -1; // если не найдено

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            result = mid;       // запоминаем
            right = mid - 1;    // ищем левее (первое вхождение)
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return result;
}

// Хеш-таблица с квадратичным пробированием
class HashTableQuadratic {
private:
    struct Entry {
        int key;
        int value;
        bool occupied; // занята ли ячейка
    };

    vector<Entry> table;
    int size;

    // хеш-функция
    int hash(int key) const {
        return key % size;
    }

public:
    // конструктор
    HashTableQuadratic(int s) : size(s) {
        table.resize(size);
        for (int i = 0; i < size; ++i) {
            table[i].occupied = false;
        }
    }

    // вставка
    void insert(int key, int value) {
        int index = hash(key);
        int i = 0;
        // квадратичное пробирование: (hash + i^2) % size
        while (table[(index + i * i) % size].occupied) {
            if (table[(index + i * i) % size].key == key) {
                table[(index + i * i) % size].value = value; // обновление
                return;
            }
            i++;
        }
        int pos = (index + i * i) % size;
        table[pos].key = key;
        table[pos].value = value;
        table[pos].occupied = true;
    }

    // поиск
    bool find(int key, int& result) const {
        int index = hash(key);
        int i = 0;
        while (table[(index + i * i) % size].occupied) {
            if (table[(index + i * i) % size].key == key) {
                result = table[(index + i * i) % size].value;
                return true;
            }
            i++;
            // защита от бесконечного цикла, если таблица полна
            if (i >= size) break;
        }
        return false;
    }
};

// Вспомогательная функция для замера времени (бинарный поиск)
long long measureBinary(int arr[], int n, int queries[], int qCount) {
    auto start = high_resolution_clock::now();
    for (int i = 0; i < qCount; ++i) {
        binarySearchFirst(arr, n, queries[i]);
    }
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

// Вспомогательная функция для замера времени (хеш-таблица)
long long measureHash(HashTableQuadratic& ht, int queries[], int qCount) {
    int val;
    auto start = high_resolution_clock::now();
    for (int i = 0; i < qCount; ++i) {
        ht.find(queries[i], val);
    }
    auto end = high_resolution_clock::now();
    return duration_cast<microseconds>(end - start).count();
}

int main() {
    setlocale(LC_ALL, "ru");

    int sizes[] = { 1000, 10000, 100000 };
    int qCount = 1000; // количество запросов

    cout << "Сравнение производительности:" << endl;
    cout << "N\t\tБинарный поиск\tХеш-таблица" << endl;

    for (int s = 0; s < 3; ++s) {
        int N = sizes[s];

        // 1. Подготовка массива (отсортирован)
        int* arr = new int[N];
        for (int i = 0; i < N; ++i) arr[i] = i;

        // 2. Подготовка хеш-таблицы (размер берем больше N для уменьшения коллизий)
        int tableSize = N * 2;
        HashTableQuadratic ht(tableSize);
        for (int i = 0; i < N; ++i) {
            ht.insert(i, i);
        }

        // 3. Генерация случайных запросов
        int* queries = new int[qCount];
        for (int i = 0; i < qCount; ++i) {
            queries[i] = rand() % N;
        }

        // 4. Замеры
        long long timeBinary = measureBinary(arr, N, queries, qCount);
        long long timeHash = measureHash(ht, queries, qCount);

        cout << N << "\t\t" << timeBinary << " мкс\t\t" << timeHash << " мкс" << endl;

        delete[] arr;
        delete[] queries;
    }

    return 0;
}