#include <iostream>
#include <stdexcept>

using namespace std;

// Свой аналог std::vector
template <typename T>
class Vector {
private:
    T* data;    // указатель на массив
    int sz;     // текущий размер
    int cap;    // выделенная емкость

    // расширение массива (O(n) - копируем все элементы)
    void reserve(int newCap) {
        if (newCap <= cap) return;
        T* newData = new T[newCap];
        for (int i = 0; i < sz; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

public:
    // конструктор по умолчанию (O(1))
    Vector() : data(nullptr), sz(0), cap(0) {}

    // деструктор (O(1) - удаление массива)
    ~Vector() {
        delete[] data;
    }

    // конструктор копирования (O(n) - копируем элементы)
    Vector(const Vector& other) : data(nullptr), sz(other.sz), cap(other.cap) {
        if (cap > 0) {
            data = new T[cap];
            for (int i = 0; i < sz; ++i) {
                data[i] = other.data[i];
            }
        }
    }

    // конструктор перемещения (O(1) - забираем указатель)
    Vector(Vector&& other) noexcept : data(other.data), sz(other.sz), cap(other.cap) {
        other.data = nullptr;
        other.sz = 0;
        other.cap = 0;
    }

    // оператор присваивания копированием (O(n) - создаем копию и меняемся)
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector temp(other);
            swap(temp);
        }
        return *this;
    }

    // оператор присваивания перемещением (O(1) - забираем ресурсы)
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            sz = other.sz;
            cap = other.cap;
            other.data = nullptr;
            other.sz = 0;
            other.cap = 0;
        }
        return *this;
    }

    // добавление в конец (O(1) амортизированная, O(n) при расширении)
    void push_back(const T& value) {
        if (sz >= cap) {
            reserve(cap == 0 ? 1 : cap * 2);
        }
        data[sz++] = value;
    }

    // текущий размер (O(1))
    int size() const { return sz; }

    // проверка на пустоту (O(1))
    bool empty() const { return sz == 0; }

    // доступ по индексу (O(1))
    T& operator[](int index) {
        if (index < 0 || index >= sz) throw out_of_range("Index out of range");
        return data[index];
    }

    // константный доступ по индексу (O(1))
    const T& operator[](int index) const {
        if (index < 0 || index >= sz) throw out_of_range("Index out of range");
        return data[index];
    }

    // обмен содержимым (O(1))
    void swap(Vector& other) noexcept {
        std::swap(data, other.data);
        std::swap(sz, other.sz);
        std::swap(cap, other.cap);
    }

    // начало массива (O(1))
    T* begin() { return data; }

    // конец массива (O(1))
    T* end() { return data + sz; }

    // константное начало (O(1))
    const T* begin() const { return data; }

    // константный конец (O(1))
    const T* end() const { return data + sz; }

    // обратный итератор
    class reverse_iterator {
    private:
        T* ptr; // текущий указатель
    public:
        // конструктор итератора (O(1))
        reverse_iterator(T* p) : ptr(p) {}

        // получение значения (O(1))
        T& operator*() { return *ptr; }

        // константное получение значения (O(1))
        const T& operator*() const { return *ptr; }

        // шаг назад (O(1))
        reverse_iterator& operator++() {
            --ptr;
            return *this;
        }

        // шаг вперед (O(1))
        reverse_iterator& operator--() {
            ++ptr;
            return *this;
        }

        // проверка на неравенство (O(1))
        bool operator!=(const reverse_iterator& other) const { return ptr != other.ptr; }

        // проверка на равенство (O(1))
        bool operator==(const reverse_iterator& other) const { return ptr == other.ptr; }
    };

    // начало обратного прохода (O(1))
    reverse_iterator rbegin() {
        return reverse_iterator(data + sz - 1);
    }

    // конец обратного прохода (O(1))
    reverse_iterator rend() {
        return reverse_iterator(data - 1);
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.push_back(40);
    v.push_back(50);

    cout << "Обычный вывод:" << endl;
    for (int x : v) {
        cout << x << " ";
    }
    cout << endl;

    cout << "Обратный вывод:" << endl;
    for (auto it = v.rbegin(); it != v.rend(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    return 0;
}