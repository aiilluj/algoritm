#include <iostream>
#include <stdexcept>

using namespace std;

// Стек
template <typename T>
class Stack {
private:
    T* data;        // массив
    int topIndex;   // индекс вершины
    int capacity;   // емкость

    // расширение массива
    void resize() {
        capacity *= 2;
        T* newData = new T[capacity];
        for (int i = 0; i <= topIndex; ++i) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

public:
    // конструктор
    Stack(int initialCapacity = 10) {
        capacity = initialCapacity;
        topIndex = -1;
        data = new T[capacity];
    }

    // деструктор
    ~Stack() {
        delete[] data;
    }

    // добавление элемента
    void push(const T& value) {
        if (topIndex >= capacity - 1) {
            resize();
        }
        data[++topIndex] = value;
    }

    // удаление элемента
    T pop() {
        if (isEmpty()) throw underflow_error("Stack is empty");
        return data[topIndex--];
    }

    // верхний элемент
    T top() const {
        if (isEmpty()) throw underflow_error("Stack is empty");
        return data[topIndex];
    }

    // проверка на пустоту
    bool isEmpty() const {
        return topIndex == -1;
    }
};

// Очередь с поддержкой максимума за O(1)
template <typename T>
class Queue {
private:
    T* data;            // массив
    T* maxData;         // массив для хранения максимумов
    int frontIndex;     // начало
    int rearIndex;      // конец
    int count;          // количество
    int capacity;       // емкость

    // расширение массива
    void resize() {
        int newCapacity = capacity * 2;
        T* newData = new T[newCapacity];
        T* newMaxData = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            newData[i] = data[(frontIndex + i) % capacity];
            newMaxData[i] = maxData[(frontIndex + i) % capacity];
        }
        delete[] data;
        delete[] maxData;
        data = newData;
        maxData = newMaxData;
        frontIndex = 0;
        rearIndex = count;
        capacity = newCapacity;
    }

public:
    // конструктор
    Queue(int initialCapacity = 10) {
        capacity = initialCapacity;
        frontIndex = 0;
        rearIndex = 0;
        count = 0;
        data = new T[capacity];
        maxData = new T[capacity];
    }

    // деструктор
    ~Queue() {
        delete[] data;
        delete[] maxData;
    }

    // добавление в конец (с обновлением максимума)
    void enqueue(const T& value) {
        if (count >= capacity) {
            resize();
        }
        data[rearIndex] = value;

        // обновляем максимум
        if (count == 0) {
            maxData[rearIndex] = value;
        }
        else {
            int prevRear = (rearIndex - 1 + capacity) % capacity;
            maxData[rearIndex] = (value > maxData[prevRear]) ? value : maxData[prevRear];
        }

        rearIndex = (rearIndex + 1) % capacity;
        count++;
    }

    // удаление из начала
    T dequeue() {
        if (isEmpty()) throw underflow_error("Queue is empty");
        T value = data[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return value;
    }

    // получение максимума за O(1)
    T getMax() const {
        if (isEmpty()) throw underflow_error("Queue is empty");
        int lastIndex = (rearIndex - 1 + capacity) % capacity;
        return maxData[lastIndex];
    }

    // проверка на пустоту
    bool isEmpty() const {
        return count == 0;
    }
};

// Дек с поддержкой максимума за O(1)
template <typename T>
class Deque {
private:
    struct Node {
        T data;
        T maxVal;       // максимум на этом отрезке
        Node* prev;
        Node* next;
        Node(const T& value, const T& maxV) : data(value), maxVal(maxV), prev(nullptr), next(nullptr) {}
    };

    Node* head;         // начало
    Node* tail;         // конец
    int count;          // количество

public:
    // конструктор
    Deque() : head(nullptr), tail(nullptr), count(0) {}

    // деструктор
    ~Deque() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // добавление в начало
    void push_front(const T& value) {
        T currentMax = (head == nullptr) ? value : (value > head->maxVal ? value : head->maxVal);
        Node* newNode = new Node(value, currentMax);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    // добавление в конец
    void push_back(const T& value) {
        T currentMax = (tail == nullptr) ? value : (value > tail->maxVal ? value : tail->maxVal);
        Node* newNode = new Node(value, currentMax);
        if (tail == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    // удаление из начала
    T pop_front() {
        if (isEmpty()) throw underflow_error("Deque is empty");
        Node* temp = head;
        T value = temp->data;
        head = head->next;
        if (head != nullptr) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        count--;
        return value;
    }

    // удаление из конца
    T pop_back() {
        if (isEmpty()) throw underflow_error("Deque is empty");
        Node* temp = tail;
        T value = temp->data;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        count--;
        return value;
    }

    // получение максимума за O(1)
    T getMax() const {
        if (isEmpty()) throw underflow_error("Deque is empty");
        return tail->maxVal;
    }

    // проверка на пустоту
    bool isEmpty() const {
        return count == 0;
    }
};

// Приоритетная очередь (Max-Heap)
template <typename T>
class PriorityQueue {
private:
    T* heap;            // массив кучи
    int count;          // количество
    int capacity;       // емкость

    // расширение массива
    void resize() {
        capacity *= 2;
        T* newHeap = new T[capacity];
        for (int i = 0; i < count; ++i) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
    }

    // просеивание вверх
    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index] > heap[parent]) {
                swap(heap[index], heap[parent]);
                index = parent;
            }
            else {
                break;
            }
        }
    }

    // просеивание вниз
    void heapifyDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < count && heap[left] > heap[largest]) largest = left;
            if (right < count && heap[right] > heap[largest]) largest = right;

            if (largest != index) {
                swap(heap[index], heap[largest]);
                index = largest;
            }
            else {
                break;
            }
        }
    }

public:
    // конструктор
    PriorityQueue(int initialCapacity = 10) {
        capacity = initialCapacity;
        count = 0;
        heap = new T[capacity];
    }

    // деструктор
    ~PriorityQueue() {
        delete[] heap;
    }

    // добавление элемента
    void push(const T& value) {
        if (count >= capacity) {
            resize();
        }
        heap[count] = value;
        heapifyUp(count);
        count++;
    }

    // извлечение максимального
    T pop() {
        if (isEmpty()) throw underflow_error("PriorityQueue is empty");
        T maxValue = heap[0];
        heap[0] = heap[count - 1];
        count--;
        heapifyDown(0);
        return maxValue;
    }

    // проверка на пустоту
    bool isEmpty() const {
        return count == 0;
    }
};

// Вспомогательная функция: перевод в двоичную
void decimalToBinary(int n) {
    Stack<int> s;
    if (n == 0) {
        cout << "0" << endl;
        return;
    }
    while (n > 0) {
        s.push(n % 2);
        n /= 2;
    }
    cout << "Двоичный вид: ";
    while (!s.isEmpty()) {
        cout << s.pop();
    }
    cout << endl;
}

// Вспомогательная функция: сортировка через PQ (Heap Sort)
void heapSort(int arr[], int size) {
    PriorityQueue<int> pq;
    for (int i = 0; i < size; ++i) {
        pq.push(arr[i]);
    }
    cout << "Отсортированный массив: ";
    while (!pq.isEmpty()) {
        cout << pq.pop() << " ";
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "ru");

    cout << "1. Стек: перевод числа 13 в двоичную" << endl;
    decimalToBinary(13);

    cout << "\n2. Очередь: поиск максимума" << endl;
    Queue<int> q;
    q.enqueue(10);
    q.enqueue(50);
    q.enqueue(20);
    cout << "Максимум в очереди: " << q.getMax() << endl;

    cout << "\n3. Дек: поиск максимума" << endl;
    Deque<int> dq;
    dq.push_back(5);
    dq.push_back(100);
    dq.push_front(20);
    cout << "Максимум в деке: " << dq.getMax() << endl;

    cout << "\n4. Приоритетная очередь: сортировка" << endl;
    int arr[] = { 4, 10, 3, 5, 1 };
    heapSort(arr, 5);

    return 0;
}