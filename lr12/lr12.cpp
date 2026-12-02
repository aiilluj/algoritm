#include <iostream>
#include <vector>
#include <climits>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <utility> // для std::pair

using namespace std;

// Класс графа
class Graph {
private:
    int V;
    vector<vector<int>> matrix; // матрица смежности

public:
    Graph(int vertices) : V(vertices) {
        // Инициализация: 0 на диагонали, INT_MAX (бесконечность) в остальных
        matrix.assign(V, vector<int>(V, INT_MAX));
        for (int i = 0; i < V; i++) matrix[i][i] = 0;
    }

    // Добавление ребра (ориентированного)
    void addEdge(int u, int v, int weight) {
        matrix[u][v] = weight;
    }

    // Заполнение случайными весами
    void generateRandomGraph(bool isDirected) {
        srand(42);
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j) continue;
                if (isDirected) {
                    if (rand() % 100 < 30) matrix[i][j] = rand() % 50 + 1;
                }
                else {
                    if (i < j && rand() % 100 < 30) {
                        int w = rand() % 50 + 1;
                        matrix[i][j] = w;
                        matrix[j][i] = w;
                    }
                }
            }
        }
    }

    // 1. Алгоритм Дейкстры без оптимизации (O(V^2))
    vector<int> dijkstra(int start) {
        vector<int> dist(V, INT_MAX);
        vector<bool> visited(V, false);
        dist[start] = 0;

        for (int i = 0; i < V - 1; i++) {
            // Поиск вершины с минимальным расстоянием
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }
            if (u == -1 || dist[u] == INT_MAX) break; // недостижимые
            visited[u] = true;

            // Релаксация ребер
            for (int v = 0; v < V; v++) {
                if (matrix[u][v] != INT_MAX && !visited[v]) {
                    if (dist[u] + matrix[u][v] < dist[v]) {
                        dist[v] = dist[u] + matrix[u][v];
                    }
                }
            }
        }
        return dist;
    }

    // 2. Алгоритм Флойда-Уоршелла с восстановлением путей
    pair<vector<vector<int>>, vector<vector<int>>> floydWarshall() {
        vector<vector<int>> dist = matrix;
        vector<vector<int>> next(V, vector<int>(V, -1)); // матрица для пути

        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i != j && dist[i][j] != INT_MAX) next[i][j] = j;
            }
        }

        // Три вложенных цикла
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX) {
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                            next[i][j] = next[i][k]; // перестраиваем путь
                        }
                    }
                }
            }
        }
        return make_pair(dist, next); // явное создание пары
    }

    // Восстановление пути для Флойда
    vector<int> getPathFloyd(int u, int v, const vector<vector<int>>& next) {
        if (next[u][v] == -1) return {};
        vector<int> path = { u };
        while (u != v) {
            u = next[u][v];
            path.push_back(u);
        }
        return path;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    // --- ЧАСТИ 1 и 2: Тестирование ---
    cout << "--- ЧАСТИ 1 и 2: Тестирование ---" << endl;
    Graph g(5);
    g.addEdge(0, 1, 2); g.addEdge(0, 2, 5);
    g.addEdge(1, 2, 1); g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 2); g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 1);

    cout << "Дейкстра (от 0):" << endl;
    vector<int> distD = g.dijkstra(0);
    for (int i = 0; i < 5; i++) {
        cout << "До " << i << ": " << (distD[i] == INT_MAX ? -1 : distD[i]) << endl;
    }

    cout << "\nФлойд-Уоршелл:" << endl;

    pair<vector<vector<int>>, vector<vector<int>>> resultF = g.floydWarshall();
    vector<vector<int>> distF = resultF.first;
    vector<vector<int>> nextF = resultF.second;

    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            cout << i << " -> " << j << ": " << distF[i][j] << " (путь: ";
            vector<int> path = g.getPathFloyd(i, j, nextF);
            for (size_t k = 0; k < path.size(); k++) {
                cout << path[k] << " ";
            }
            cout << ")" << endl;
        }
    }

    // --- ЧАСТЬ 3: Сравнение производительности ---
    cout << "\n--- ЧАСТЬ 3: Сравнение производительности ---" << endl;
    vector<int> sizes = { 10, 20, 50, 100 };

    cout << "V\tДейкстра (мкс)\tФлойд (мкс)" << endl;
    cout << "-----------------------------------" << endl;

    for (int V : sizes) {
        Graph testG(V);
        testG.generateRandomGraph(false); // неориентированный

        // Дейкстра
        auto start = chrono::high_resolution_clock::now();
        testG.dijkstra(0);
        auto end = chrono::high_resolution_clock::now();
        auto timeDijkstra = chrono::duration_cast<chrono::microseconds>(end - start).count();

        // Флойд
        start = chrono::high_resolution_clock::now();
        testG.floydWarshall();
        end = chrono::high_resolution_clock::now();
        auto timeFloyd = chrono::duration_cast<chrono::microseconds>(end - start).count();

        cout << V << "\t" << timeDijkstra << "\t\t" << timeFloyd << endl;
    }

    return 0;
}