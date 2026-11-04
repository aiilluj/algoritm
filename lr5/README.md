МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ РОССИЙСКОЙ ФЕДЕРАЦИИ
Федеральное государственное автономное образовательное учреждение высшего образования
«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»
Институт информационных технологий и кибербезопасности
Кафедра программной инженерии

# Отчет по лабораторной работе № 5

**Вариант 3**

**Тема:** «Стек, очередь, дек, приоритетная очередь»

**Дисциплина:** «Алгоритмы и структуры данных»

**Выполнил:**
Студент группы ПИЖ-б-о-25-1 (1),
направление подготовки: 09.03.04 «Программная инженерия»
Алейникова Юлия Андреевна

**Проверила:**
ассистент кафедры перспективной инженерии
Белик Ангелина Игоревна

Ставрополь 2026

---

## Цели работы

1. Реализовать основные линейные структуры данных: стек, очередь, дек и приоритетную очередь
2. Освоить принципы LIFO (стек) и FIFO (очередь)
3. Научиться реализовывать эти структуры на основе динамического массива и связного списка
4. Изучить применение стека для решения задач (проверка скобок, обратная польская запись)
5. Реализовать приоритетную очередь на основе кучи (heap)


## Индивидуальное задание

**Задание варианта:** необходимо реализовать 4 структуры данных и решить с их помощью следующие задачи:

1. Стек: Перевести число из десятичной системы в двоичную.
2. Очередь: Найти максимальный элемент в очереди за O(1).
3. Дек: Найти максимальный элемент в деке за O(1).
4. Приоритетная очередь: Сортировка с помощью приоритетной очереди (Heap Sort).

### Решение

```cpp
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
        } else {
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
        } else {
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
        } else {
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
            } else {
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
            } else {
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
    int arr[] = {4, 10, 3, 5, 1};
    heapSort(arr, 5);

    return 0;
}
```

![Программа задания 1](screen/1.png)

Рисунок 1 – Результат выполнения программы.


### Анализ сложности операций

| Структура | Операция | Сложность | Пояснение |
| :--- | :--- | :--- | :--- |
| **Стек** | `push` | O(1) амортиз. | Добавление в конец массива. |
| | `pop`, `top` | O(1) | Доступ по индексу. |
| **Очередь** | `enqueue` | O(1) амортиз. | Вставка в кольцевой буфер. |
| | `dequeue` | O(1) | Сдвиг индекса начала. |
| | `getMax` | O(1) | Храним максимум в отдельном массиве. |
| **Дек** | `push_front/back` | O(1) | Вставка в двусвязный список. |
| | `pop_front/back` | O(1) | Удаление из списка. |
| | `getMax` | O(1) | Храним максимум в узле. |
| **Приоритетная очередь** | `push` | O(log n) | Просеивание вверх. |
| | `pop` | O(log n) | Просеивание вниз. |
| | `Heap Sort` | O(n log n) | n извлечений из кучи. |


**Ссылка на GitHub:** https://github.com/aiilluj/algorithm.git

## 3. Контрольные вопросы

1. В чём заключается принцип работы стека (LIFO)?
LIFO (Last In, First Out) — «последним пришёл, первым ушёл». Элемент, добавленный последним, извлекается первым. Аналогия: стопка тарелок.

2. В чём заключается принцип работы очереди (FIFO)?
FIFO (First In, First Out) — «первым пришёл, первым ушёл». Элементы извлекаются в том же порядке, в котором добавлялись. Аналогия: очередь в магазине.

3. Чем дек отличается от обычной очереди?
Дек (Double-Ended Queue) позволяет добавлять и удалять элементы с обоих концов (и в начало, и в конец), тогда как обычная очередь — только с одного конца (в конец добавляем, из начала удаляем).

4. Что такое приоритетная очередь? Где она применяется?
Это структура, где каждый элемент имеет приоритет. Элемент с наивысшим приоритетом извлекается первым. Применяется в планировщиках задач ОС, алгоритмах сжатия (Хаффман), алгоритме Дейкстры.

5. Как реализовать стек на основе динамического массива?
Хранить массив и индекс topIndex (изначально -1). При push увеличивать индекс и записывать значение. При pop возвращать значение и уменьшать индекс.

6. Как реализовать очередь на основе кольцевого буфера?
Выделить массив фиксированного размера. Хранить индексы front и rear. При добавлении rear = (rear + 1) % capacity, при удалении front = (front + 1) % capacity. Это позволяет эффективно использовать память.

7. Почему приоритетную очередь обычно реализуют на куче?
Куча (Heap) обеспечивает вставку и извлечение максимума/минимума за O(log n), что является оптимальным балансом. Массив потребовал бы O(n) на вставку, а сбалансированное дерево — больше памяти на указатели.

8. Какова сложность операций push и pop в стеке?
push: O(1) амортизированная (O(n) при редком расширении массива). pop: O(1).

9. Какова сложность операций enqueue и dequeue в очереди?
enqueue: O(1) амортизированная. dequeue: O(1).

10. Какова сложность операций в приоритетной очереди? Почему?
push и pop: O(log n). Потому что при добавлении/удалении нужно «просеивать» элемент по дереву кучи, высота которого равна log n.

11. Как проверить правильность расстановки скобок с помощью стека?
Идём по строке. Если открывающая скобка — кладём в стек. Если закрывающая — проверяем, что вершина стека соответствует ей, и извлекаем. В конце стек должен быть пуст.

12. Как реализовать очередь на двух стеках? Какова сложность?
Stack1 для входящих, Stack2 для исходящих. При enqueue кладём в Stack1 (O(1)). При dequeue, если Stack2 пуст, перекладываем всё из Stack1 в Stack2 (O(n)) и извлекаем (O(1)). Амортизированная сложность dequeue — O(1).

13. Как реализовать дек на основе двусвязного списка?
Хранить указатели head и tail. Добавление/удаление с концов выполняется за O(1) путем изменения соответствующих указателей next и prev.

14. Как реализовать дек на основе кольцевого буфера?
Аналогично очереди, но добавить операции изменения front назад (при push_front) и rear вперёд (при push_back), не забывая про модульную арифметику.

15. Как реализовать стек с поддержкой получения минимума за O(1)?
Хранить дополнительный стек minStack. При push(x) в основной стек кладём x, а в minStack кладём min(x, minStack.top()). Тогда getMin() просто возвращает minStack.top().

## 4. Вывод

В ходе выполнения лабораторной работы я реализовал четыре классические структуры данных: стек, очередь, дек и приоритетную очередь. С их помощью были решены прикладные задачи: перевод в двоичную систему, поиск максимума и сортировка (Heap Sort). Я закрепил понимание принципов LIFO, FIFO, а также работы с кучей. Особое внимание было уделено оптимизации поиска максимума в очереди и деке до O(1) за счет хранения дополнительных структур.