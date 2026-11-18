МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ РОССИЙСКОЙ ФЕДЕРАЦИИ
Федеральное государственное автономное образовательное учреждение высшего образования
«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»
Институт информационных технологий и кибербезопасности
Кафедра программной инженерии

# Отчет по лабораторной работе № 9

**Вариант 3**

**Тема:** «Бинарное дерево. Обходы. BST»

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

1. Реализовать структуру данных «бинарное дерево» и изучить различные способы его обхода (прямой, симметричный, обратный, уровневый).
2. Реализовать бинарное дерево поиска (BST) с операциями вставки, удаления и поиска.
3. Освоить применение рекурсии для работы с деревьями.
4. Проанализировать сложность операций в BST.
5. Научиться визуализировать структуру дерева.


## Индивидуальное задание

**Задание варианта:** 

1. **Часть 1 (Бинарное дерево):** Обязательные операции `preOrder`, `inOrder`, `postOrder`. Дополнительно: вычислить высоту дерева.
2. **Часть 2 (BST):** Обязательные операции `insert`, `search`, `inOrder`. Дополнительно: найти k-й наибольший элемент.
3. **Часть 3 (Применение BST):** Создать BST из 20 случайных чисел, вывести симметричный обход (отсортированный), найти min и max, высоту, удалить введенный элемент.

### Решение

```cpp
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

// ОБЩАЯ СТРУКТУРА УЗЛА
struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// ЧАСТЬ 1: БИНАРНОЕ ДЕРЕВО
class BinaryTree {
private:
    Node* root;

    // прямой обход: корень -> лево -> право
    void preOrder(Node* node) {
        if (node == nullptr) return;
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    }

    // симметричный обход: лево -> корень -> право
    void inOrder(Node* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }

    // обратный обход: лево -> право -> корень
    void postOrder(Node* node) {
        if (node == nullptr) return;
        postOrder(node->left);
        postOrder(node->right);
        cout << node->data << " ";
    }

    // высота дерева (лист = 0, пустое = -1)
    int height(Node* node) {
        if (node == nullptr) return -1;
        return 1 + max(height(node->left), height(node->right));
    }

    // очистка памяти
    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroy(root); }

    // создание дерева из методички
    void buildSample() {
        root = new Node(10);
        root->left = new Node(5);
        root->right = new Node(15);
        root->left->left = new Node(3);
        root->left->right = new Node(7);
        root->right->right = new Node(20);
        root->left->right->left = new Node(6);
        root->right->right->left = new Node(18);
    }

    void printPreOrder() { preOrder(root); cout << endl; }
    void printInOrder() { inOrder(root); cout << endl; }
    void printPostOrder() { postOrder(root); cout << endl; }
    int getTreeHeight() { return height(root); }
};

//  ЧАСТЬ 2 и 3: БИНАРНОЕ ДЕРЕВО ПОИСКА (BST)
class BST {
private:
    Node* root;

    // вставка элемента
    Node* insert(Node* node, int key) {
        if (node == nullptr) return new Node(key);
        if (key < node->data) node->left = insert(node->left, key);
        else if (key > node->data) node->right = insert(node->right, key);
        return node;
    }

    // поиск элемента
    Node* search(Node* node, int key) {
        if (node == nullptr || node->data == key) return node;
        if (key < node->data) return search(node->left, key);
        return search(node->right, key);
    }

    // симметричный обход (выводит по возрастанию)
    void inOrder(Node* node) {
        if (node == nullptr) return;
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }

    // поиск k-го наибольшего (идем справа налево)
    void findKthLargest(Node* node, int& k, int& result) {
        if (node == nullptr || k == 0) return;
        findKthLargest(node->right, k, result); // сначала права (большие)
        if (k > 0) {
            k--;
            if (k == 0) result = node->data;
        }
        findKthLargest(node->left, k, result);  // потом лево
    }

    // поиск минимального узла (для удаления)
    Node* findMin(Node* node) {
        while (node && node->left != nullptr) node = node->left;
        return node;
    }

    // удаление узла (3 случая)
    Node* remove(Node* node, int key) {
        if (node == nullptr) return nullptr;
        if (key < node->data) node->left = remove(node->left, key);
        else if (key > node->data) node->right = remove(node->right, key);
        else {
            // 0 или 1 потомок
            if (node->left == nullptr) { Node* t = node->right; delete node; return t; }
            if (node->right == nullptr) { Node* t = node->left; delete node; return t; }
            // 2 потомка: берем минимум из правого поддерева
            Node* t = findMin(node->right);
            node->data = t->data;
            node->right = remove(node->right, t->data);
        }
        return node;
    }

    // высота (нужна для части 3)
    int height(Node* node) {
        if (node == nullptr) return -1;
        return 1 + max(height(node->left), height(node->right));
    }

    // очистка памяти
    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key) != nullptr; }
    void print() { inOrder(root); cout << endl; }
    int getKthLargest(int k) { int res = -1; findKthLargest(root, k, res); return res; }
    void removeNode(int key) { root = remove(root, key); }
    int getTreeHeight() { return height(root); }

    // поиск минимума и максимума (для части 3)
    int getMin() { Node* curr = root; while (curr && curr->left) curr = curr->left; return curr ? curr->data : -1; }
    int getMax() { Node* curr = root; while (curr && curr->right) curr = curr->right; return curr ? curr->data : -1; }
};

int main() {
    setlocale(LC_ALL, "ru");

    // ----- ЧАСТЬ 1 -----
    cout << "--- ЧАСТЬ 1: Обходы и высота ---" << endl;
    BinaryTree bt;
    bt.buildSample();
    cout << "Pre-order:  "; bt.printPreOrder();
    cout << "In-order:   "; bt.printInOrder();
    cout << "Post-order: "; bt.printPostOrder();
    cout << "Высота:     " << bt.getTreeHeight() << "\n\n";

    // ----- ЧАСТЬ 2 -----
    cout << "--- ЧАСТЬ 2: BST и k-й наибольший ---" << endl;
    BST bst;
    bst.insert(50); bst.insert(30); bst.insert(70);
    bst.insert(20); bst.insert(40); bst.insert(60); bst.insert(80);
    cout << "Дерево: "; bst.print();
    cout << "3-й наибольший: " << bst.getKthLargest(3) << "\n\n";

    // ----- ЧАСТЬ 3 -----
    cout << "--- ЧАСТЬ 3: Применение BST ---" << endl;
    BST appTree;
    cout << "Случайные числа (N=20): ";
    srand(42); // фикс. seed для одинакового вывода при проверке
    for (int i = 0; i < 20; i++) {
        int num = rand() % 100; // от 0 до 99
        cout << num << " ";
        appTree.insert(num);
    }
    cout << "\nОтсортировано: ";
    appTree.print();
    
    cout << "Минимум: " << appTree.getMin() << endl;
    cout << "Максимум: " << appTree.getMax() << endl;
    cout << "Высота: " << appTree.getTreeHeight() << endl;

    int toDelete;
    cout << "Введите число для удаления: ";
    cin >> toDelete;
    
    appTree.removeNode(toDelete);
    cout << "После удаления " << toDelete << ": ";
    appTree.print();

    return 0;
}
```

![Программа задания 1](screen/1.PNG)

Рисунок 1 – Результат выполнения программы.


### Анализ сложности операций

| Структура | Операция | Сложность | Пояснение |
| :--- | :--- | :--- | :--- |
| **Бинарное дерево** | Обходы (pre/in/post) | O(n) | Посещаем каждый узел ровно один раз. |
| | Поиск высоты | O(n) | Нужно обойти все узлы для нахождения максимума. |
| **BST** | `insert` | O(log n) в среднем | Спуск по дереву от корня до листа. В худшем (вырожденном) — O(n). |
| | `search` | O(log n) в среднем | Сравнение с ключом и переход в нужное поддерево. В худшем — O(n). |
| | `remove` | O(log n) в среднем | Поиск узла + удаление (переподвешивание ветвей). В худшем — O(n). |
| | k-й наибольший | O(h) | Обход справа налево (h — высота дерева), в среднем O(log n). |


**Ссылка на GitHub:** https://github.com/aiilluj/algorithm.git

## 3. Контрольные вопросы

**1. Что такое бинарное дерево? Из каких элементов оно состоит?**

Бинарное дерево — это иерархическая структура данных, где каждый узел имеет не более двух потомков (левого и правого). Состоит из узлов (содержащих данные) и связей между ними (указателей).

**2. В чём отличие бинарного дерева от бинарного дерева поиска (BST)?**

В обычном бинарном дереве значения могут располагаться как угодно. В BST строго соблюдается правило: все значения в левом поддереве меньше значения узла, а все значения в правом — больше.

**3. Какие существуют виды обхода бинарного дерева? В чём их особенности?**

Прямой (Pre-order: Корень-Лево-Право), Симметричный (In-order: Лево-Корень-Право), Обратный (Post-order: Лево-Право-Корень), Уровневый (Level-order: по уровням сверху вниз).

**4. Какой обход даёт отсортированную последовательность для BST?**

Симметричный (In-order). Так как мы сначала обходим левое (меньшее) поддерево, затем корень, затем правое (большее).

**5. Какова сложность операций поиска, вставки и удаления в BST? От чего она зависит?**

В среднем O(log n). Зависит от высоты дерева. Если дерево сбалансировано, высота ~log n. В худшем случае (вырожденное дерево) — O(n).

**6. Что происходит с BST, если вставлять элементы в отсортированном порядке?**

Дерево вырождается в односвязный список. Высота становится равной n, и все операции деградируют до O(n).

**7. Какие три случая нужно рассмотреть при удалении узла из BST?**

1. Узел — лист (просто удаляем).
2. Узел имеет одного потомка (заменяем узел его потомком).
3. Узел имеет двух потомков (находим минимум в правом поддереве, копируем его значение в удаляемый узел и удаляем тот узел).

**8. Как найти наименьший элемент в BST? Наибольший?**

Наименьший: идти по левым потомкам до конца. Наибольший: идти по правым потомкам до конца.

**9. Как вычислить высоту бинарного дерева рекурсивно?**

Высота узла = 1 + max(высота левого поддерева, высота правого поддерева). База рекурсии: пустое дерево имеет высоту -1 (или 0, в зависимости от соглашения).

**10. Что такое наименьший общий предок (LCA) двух узлов в дереве?**

Это самый глубокий узел, который является предком обоих заданных узлов (то есть от него можно дойти до обоих).

**11. Как проверить, является ли бинарное дерево BST?**

Сделать симметричный обход (in-order) и проверить, что последовательность строго возрастает. Либо рекурсивно проверять границы для каждого узла.

**12. Что такое сбалансированное дерево? Почему это важно для производительности?**

Дерево, у которого разница высот левого и правого поддеревьев для каждого узла не превышает 1 (AVL) или цвета сбалансированы (Красно-черное). Это гарантирует высоту O(log n) и быстрые операции.

**13. Как преобразовать несбалансированное BST в сбалансированное?**

Сохранить in-order обход в массив (получим отсортированный массив). Затем рекурсивно строить дерево, беря середину массива как корень.

**14. Как восстановить дерево по массиву обхода (in-order + pre-order)?**

Первый элемент pre-order — корень. Находим его в in-order: всё слева — левое поддерево, всё справа — правое. Рекурсивно повторяем для подмассивов.

**15. Как реализовать итеративный (не рекурсивный) обход бинарного дерева?**

Использовать стек. Например, для in-order: идем влево до упора, складывая узлы в стек. Затем извлекаем узел, выводим его и переходим в его правое поддерево.

## 4. Вывод

В ходе выполнения лабораторной работы я реализовала структуру данных «бинарное дерево» и изучила различные способы его обхода. Также я реализовала бинарное дерево поиска (BST) с операциями вставки, поиска и удаления (включая все три случая удаления). Дополнительно я реализовала поиск k-го наибольшего элемента и применила BST для работы со случайными числами. В процессе работы я закрепила навыки работы с рекурсией, указателями и динамической памятью, а также проанализировала сложность операций.