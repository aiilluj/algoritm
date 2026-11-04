#include <iostream>
#include <stdexcept>

using namespace std;

// Односвязный список
template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;         // данные
        Node* next;     // указатель на следующий узел
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;         // указатель на начало списка
    Node* tail;         // указатель на конец списка
    int count;          // количество элементов

public:
    // итератор для обхода (range-based for)
    class Iterator {
    private:
        Node* ptr;      // текущий узел
    public:
        Iterator(Node* p) : ptr(p) {}

        // разыменование (получить данные)
        T& operator*() { return ptr->data; }

        // переход к следующему (O(1))
        Iterator& operator++() { ptr = ptr->next; return *this; }

        // проверка на неравенство
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }

        // проверка на равенство
        bool operator==(const Iterator& other) const { return ptr == other.ptr; }
    };

    // конструктор (O(1))
    SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // деструктор (O(n) - удаляем все узлы)
    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // вставка в конец (O(1) благодаря tail)
    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    // вставка в начало (O(1))
    void push_front(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        if (tail == nullptr) tail = newNode;
        count++;
    }

    // начало списка (O(1))
    Iterator begin() { return Iterator(head); }

    // конец списка (O(1))
    Iterator end() { return Iterator(nullptr); }

    // доступ по индексу (O(n) - проходим от head до index)
    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw out_of_range("Index out of range");
        }
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    // вывод списка (O(n) - проходим все узлы)
    void print() const {
        Node* current = head;
        cout << "[";
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) cout << ", ";
            current = current->next;
        }
        cout << "]" << endl;
    }
};

// Двусвязный список
template <typename T>
class DoublyLinkedList {
private:
    struct DNode {
        T data;         // данные
        DNode* prev;    // указатель на предыдущий узел
        DNode* next;    // указатель на следующий узел
        DNode(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    DNode* head;        // указатель на начало списка
    DNode* tail;        // указатель на конец списка
    int count;          // количество элементов

public:
    // итератор для обхода (range-based for)
    class Iterator {
    private:
        DNode* ptr;     // текущий узел
    public:
        Iterator(DNode* p) : ptr(p) {}

        // разыменование (получить данные)
        T& operator*() { return ptr->data; }

        // переход к следующему (O(1))
        Iterator& operator++() { ptr = ptr->next; return *this; }

        // проверка на неравенство
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }

        // проверка на равенство
        bool operator==(const Iterator& other) const { return ptr == other.ptr; }
    };

    // конструктор (O(1))
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // деструктор (O(n) - удаляем все узлы)
    ~DoublyLinkedList() {
        while (head != nullptr) {
            DNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // вставка в конец (O(1) благодаря tail)
    void push_back(const T& value) {
        DNode* newNode = new DNode(value);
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

    // начало списка (O(1))
    Iterator begin() { return Iterator(head); }

    // конец списка (O(1))
    Iterator end() { return Iterator(nullptr); }

    // доступ по индексу (O(n) - хотя есть prev, в данной реализации идем с начала)
    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw out_of_range("Index out of range");
        }
        DNode* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    // вывод списка (O(n) - проходим все узлы)
    void print() const {
        DNode* current = head;
        cout << "[";
        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) cout << ", ";
            current = current->next;
        }
        cout << "]" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    cout << "Односвязный список:" << endl;
    SinglyLinkedList<int> sll;
    sll.push_back(10);
    sll.push_back(20);
    sll.push_back(30);

    sll.print();

    cout << "Элемент по индексу 1: " << sll[1] << endl;

    try {
        cout << "Элемент по индексу 5: " << sll[5] << endl;
    }
    catch (const out_of_range& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    cout << "\nДвусвязный список:" << endl;
    DoublyLinkedList<int> dll;
    dll.push_back(100);
    dll.push_back(200);
    dll.push_back(300);

    dll.print();

    cout << "Элемент по индексу 2: " << dll[2] << endl;

    return 0;
}