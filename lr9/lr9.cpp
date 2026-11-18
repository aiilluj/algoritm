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

// БИНАРНОЕ ДЕРЕВО 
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

    // создание дерева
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

// БИНАРНОЕ ДЕРЕВО ПОИСКА (BST)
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