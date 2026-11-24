МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ РОССИЙСКОЙ ФЕДЕРАЦИИ
Федеральное государственное автономное образовательное учреждение высшего образования
«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»
Институт информационных технологий и кибербезопасности
Кафедра программной инженерии

# Отчет по лабораторной работе № 10

**Вариант 3**

**Тема:** «AVL-дерево. Префиксное дерево (Trie)»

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

## 1. Цели работы

1. Реализовать самобалансирующееся AVL-дерево с операциями вставки, удаления и поиска.
2. Освоить механизмы балансировки: малые и большие повороты (правый, левый, правый-левый, левый-правый).
3. Изучить структуру данных «префиксное дерево» (Trie) для эффективного хранения и поиска строк.
4. Реализовать операции вставки, поиска и удаления в Trie.
5. Сравнить производительность AVL-дерева, BST и Trie для различных типов данных.

## 2. Индивидуальное задание

1. **Часть 1 (AVL-дерево):** Обязательные операции: вставка, балансировка. Дополнительно: поиск элемента.
2. **Часть 2 (Trie):** Обязательные операции: вставка, поиск, поиск по префиксу. Дополнительно: получение всех слов.
3. **Часть 3 (Сравнительный анализ):** Реализовать AVL и BST, сравнить время вставки и поиска для N = 1000, 5000, 10000 элементов.

### Решение

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;

// структура узла AVL-дерева
struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

// класс самобалансирующегося AVL-дерева
class AVLTree {
private:
    AVLNode* root;

    // высота узла (0 если nullptr)
    int height(AVLNode* node) {
        return node ? node->height : 0;
    }

    // фактор баланса (разница высот левого и правого поддеревьев)
    int balanceFactor(AVLNode* node) {
        return node ? height(node->left) - height(node->right) : 0;
    }

    // обновление высоты узла
    void updateHeight(AVLNode* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    // правый поворот (при левом перевесе)
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        // переподвешиваем ветви
        x->right = y;
        y->left = T2;
        // обновляем высоты (сначала нижний узел, потом верхний)
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // левый поворот (при правом перевесе)
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        // переподвешиваем ветви
        y->left = x;
        x->right = T2;
        // обновляем высоты
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // балансировка узла после вставки
    AVLNode* balance(AVLNode* node) {
        if (node == nullptr) return nullptr;
        updateHeight(node);
        int bf = balanceFactor(node);

        // если левое поддерево выше
        if (bf > 1) {
            // если левый потомок имеет правый перевес — двойной поворот
            if (balanceFactor(node->left) < 0) {
                node->left = leftRotate(node->left);
            }
            // малый правый поворот
            return rightRotate(node);
        }
        // если правое поддерево выше
        if (bf < -1) {
            // если правый потомок имеет левый перевес — двойной поворот
            if (balanceFactor(node->right) > 0) {
                node->right = rightRotate(node->right);
            }
            // малый левый поворот
            return leftRotate(node);
        }
        return node;
    }

    // рекурсивная вставка
    AVLNode* insert(AVLNode* node, int key) {
        if (node == nullptr) return new AVLNode(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        else return node; // дубликаты не добавляем
        return balance(node); // балансируем на обратном пути
    }

    // рекурсивный поиск
    bool search(AVLNode* node, int key) {
        if (node == nullptr) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    // очистка памяти
    void destroy(AVLNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key); }
};

// класс префиксного дерева
class Trie {
private:
    // узел префиксного дерева
    struct TrieNode {
        TrieNode* children[26]; // массив указателей на потомков (a-z)
        bool isEndOfWord;       // флаг: является ли узел концом слова
        
        TrieNode() : isEndOfWord(false) {
            for (int i = 0; i < 26; i++) children[i] = nullptr;
        }
    };
    
    TrieNode* root;

    // рекурсивный сбор всех слов из поддерева
    void collectWords(TrieNode* node, string current, vector<string>& result) {
        if (node->isEndOfWord) result.push_back(current);
        // проходим по всем возможным буквам
        for (int i = 0; i < 26; i++) {
            if (node->children[i] != nullptr) {
                // добавляем букву к текущему слову и идем глубже
                collectWords(node->children[i], current + char('a' + i), result);
            }
        }
    }

    // очистка памяти
    void destroy(TrieNode* node) {
        if (node == nullptr) return;
        for (int i = 0; i < 26; i++) destroy(node->children[i]);
        delete node;
    }

public:
    Trie() : root(new TrieNode()) {}
    ~Trie() { destroy(root); }

    // вставка слова в дерево
    void insert(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a'; // получаем индекс буквы от 0 до 25
            if (current->children[index] == nullptr) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index]; // спускаемся
        }
        current->isEndOfWord = true; // помечаем конец слова
    }

    // поиск точного слова
    bool search(const string& word) {
        TrieNode* current = root;
        for (char ch : word) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) return false; // ветки нет
            current = current->children[index];
        }
        return current->isEndOfWord; // слово есть, если дошли до конца и флаг стоит
    }

    // поиск по префиксу
    bool startsWith(const string& prefix) {
        TrieNode* current = root;
        for (char ch : prefix) {
            int index = ch - 'a';
            if (current->children[index] == nullptr) return false;
            current = current->children[index];
        }
        return true; // если дошли до конца префикса, значит он есть
    }

    // получение всех слов (доп. задание варианта 3)
    vector<string> getAllWords() {
        vector<string> result;
        collectWords(root, "", result);
        return result;
    }
};

// структура узла обычного BST
struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int k) : key(k), left(nullptr), right(nullptr) {}
};

// класс обычного BST для сравнения
class BST {
private:
    BSTNode* root;

    BSTNode* insert(BSTNode* node, int key) {
        if (node == nullptr) return new BSTNode(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        return node;
    }

    bool search(BSTNode* node, int key) {
        if (node == nullptr) return false;
        if (key == node->key) return true;
        if (key < node->key) return search(node->left, key);
        return search(node->right, key);
    }

    // очистка памяти
    void destroy(BSTNode* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }
    void insert(int key) { root = insert(root, key); }
    bool search(int key) { return search(root, key); }
};

int main() {
    setlocale(LC_ALL, "ru");

    // тестирование AVL-дерева
    cout << "AVL-дерево" << endl;
    AVLTree avl;
    avl.insert(10); avl.insert(20); avl.insert(30); // вызовет левый поворот
    avl.insert(40); avl.insert(50); avl.insert(25); // вызовет правый-левый
    cout << "Поиск 25: " << (avl.search(25) ? "Найден" : "Не найден") << endl;
    cout << "Поиск 100: " << (avl.search(100) ? "Найден" : "Не найден") << "\n\n";

    // тестирование Trie
    cout << "Trie" << endl;
    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("cart");
    trie.insert("dog");
    
    cout << "search(\"car\"): " << (trie.search("car") ? "найдено" : "не найдено") << endl;
    cout << "search(\"cattle\"): " << (trie.search("cattle") ? "найдено" : "не найдено") << endl;
    cout << "startsWith(\"ca\"): " << (trie.startsWith("ca") ? "true" : "false") << endl;
    
    cout << "Все слова: ";
    vector<string> words = trie.getAllWords();
    for (const auto& w : words) cout << w << " ";
    cout << "\n\n";

    // сравнение AVL и BST
    cout << "Сравнение AVL и BST" << endl;
    // Берем отсортированный массив, чтобы показать деградацию BST
    vector<int> sizes = {1000, 5000, 10000};
    
    for (int N : sizes) {
        AVLTree myAVL;
        BST myBST;
        
        // замер времени вставки в AVL
        auto start = chrono::high_resolution_clock::now();
        for (int i = 1; i <= N; i++) myAVL.insert(i);
        auto end = chrono::high_resolution_clock::now();
        auto avlInsertTime = chrono::duration_cast<chrono::microseconds>(end - start).count();
        
        // замер времени вставки в BST
        start = chrono::high_resolution_clock::now();
        for (int i = 1; i <= N; i++) myBST.insert(i);
        end = chrono::high_resolution_clock::now();
        auto bstInsertTime = chrono::duration_cast<chrono::microseconds>(end - start).count();

        // замер времени поиска в AVL
        start = chrono::high_resolution_clock::now();
        myAVL.search(N);
        end = chrono::high_resolution_clock::now();
        auto avlSearchTime = chrono::duration_cast<chrono::microseconds>(end - start).count();

        // замер времени поиска в BST
        start = chrono::high_resolution_clock::now();
        myBST.search(N);
        end = chrono::high_resolution_clock::now();
        auto bstSearchTime = chrono::duration_cast<chrono::microseconds>(end - start).count();

        cout << "N = " << N << ":" << endl;
        cout << "  Вставка (AVL/BST): " << avlInsertTime << " / " << bstInsertTime << " мкс" << endl;
        cout << "  Поиск   (AVL/BST): " << avlSearchTime << " / " << bstSearchTime << " мкс" << endl;
    }

    return 0;
}
```

![Программа](screen/1.PNG)

Рисунок 1 – Результат выполнения программы.

## 3. Анализ сложности операций

1. **AVL-дерево (вставка):** O(log n) – после добавления элемента происходит пересчет высот и, при необходимости, повороты. Высота дерева всегда логарифмическая.
2. **AVL-дерево (поиск):** O(log n) – спуск по дереву, глубина которого не превышает log n.
3. **Trie (вставка):** O(L) – где L – длина слова. Мы проходим по каждому символу строки.
4. **Trie (поиск):** O(L) – также зависит от длины искомого слова.
5. **Trie (получение всех слов):** O(V * L) – где V – количество слов, L – средняя длина (обход всего дерева).
6. **Обычный BST (вставка/поиск):** O(log n) в среднем, но O(n) в худшем случае (при вставке отсортированных данных дерево вырождается в список).

**Ссылка на GitHub:** https://github.com/aiilluj/algorithm.git

## 4. Ответы на контрольные вопросы

1. **Что такое AVL-дерево?**
Это самобалансирующееся бинарное дерево поиска, в котором для каждого узла разница высот левого и правого поддеревьев (фактор баланса) не превышает 1.

2. **Что такое фактор баланса?**
Это разница между высотой левого и правого поддеревьев узла: `bf = height(left) - height(right)`. Допустимые значения: -1, 0, 1.

3. **Какие виды поворотов существуют в AVL-дереве?**
Малые (одинарные): правый и левый. Большие (двойные): левый-правый (LR) и правый-левый (RL).

4. **Когда выполняется правый поворот?**
Когда фактор баланса узла больше 1 (левое поддерево выше), и фактор баланса левого потомка ≥ 0.

5. **Когда выполняется левый поворот?**
Когда фактор баланса узла меньше -1 (правое поддерево выше), и фактор баланса правого потомка ≤ 0.

6. **Когда выполняется левый-правый поворот?**
Когда фактор баланса узла больше 1 (левое выше), но левый потомок имеет отрицательный фактор баланса (его правое поддерево выше).

7. **Что такое Trie?**
Это префиксное дерево, структура данных для хранения строк. Каждый узел представляет собой символ, а путь от корня к узлу образует префикс слова.

8. **В чем преимущество Trie перед BST для строк?**
Trie выполняет поиск и вставку за O(L), где L – длина строки, независимо от количества слов. В BST же сравнение строк занимает время, а при неудачном выборе данных дерево может выродиться.

9. **Как хранятся дочерние узлы в Trie?**
Обычно в виде массива указателей фиксированного размера (например, 26 для букв английского алфавита) или через хеш-таблицу (если алфавит большой).

10. **Что означает флаг `isEndOfWord`?**
Он указывает, что путь от корня до текущего узла образует завершенное слово, а не просто префикс.

11. **Можно ли в Trie хранить числа?**
Да, если преобразовать их в строки или использовать массив детей размером 10 (для цифр 0-9).

12. **Зачем нужна балансировка деревьев?**
Чтобы предотвратить вырождение дерева в связный список. Это гарантирует, что операции поиска, вставки и удаления будут выполняться за O(log n), а не за O(n).

13. **В чем разница между AVL и Красно-черным деревом?**
AVL строже балансируется (разница высот ≤ 1), поэтому поиск в нем быстрее. Красно-черное дерево балансируется слабее, но требует меньше поворотов при вставке/удалении.

14. **Как удалить слово из Trie?**
Нужно сначала найти его. Затем снять флаг `isEndOfWord`. После этого (опционально) можно пройтись вверх и удалить узлы, у которых нет других детей.

15. **Где применяется Trie?**
В поисковых системах (автодополнение), при проверке орфографии, в IP-маршрутизации (Trie для битовых строк) и в словарях.

## 5. Вывод

В ходе выполнения лабораторной работы я реализовала структуру данных «AVL-дерево» с механизмами балансировки (одинарные и двойные повороты) и поиском элементов. Также я реализовала префиксное дерево (Trie) с операциями вставки, поиска и получения всех слов. Дополнительно я провела сравнительный анализ производительности AVL-дерева и обычного BST, который наглядно показал, что на отсортированных данных обычное BST деградирует в список (поиск за O(n)), тогда как AVL-дерево благодаря балансировке сохраняет логарифмическую сложность O(log n). Все поставленные цели были достигнуты.