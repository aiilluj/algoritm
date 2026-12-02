#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// Класс ориентированного графа на основе списка смежности
class Graph {
private:
    int V; // количество вершин
    vector<vector<int>> adj; // список смежности

    // Вспомогательный метод для рекурсивного DFS
    void DFS_util(int v, vector<bool>& visited) {
        visited[v] = true;
        cout << v << " ";

        // Идем вглубь по всем соседям, в которых еще не были
        for (int u : adj[v]) {
            if (!visited[u]) DFS_util(u, visited);
        }
    }

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }

    // Добавление ориентированного ребра
    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    // Обход в глубину (DFS) с выводом порядка
    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "DFS от " << start << ": ";
        DFS_util(start, visited);
        cout << endl;
    }

    // Обход в ширину (BFS) с выводом порядка
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS от " << start << ": ";
        while (!q.empty()) {
            int v = q.front(); // берем первый элемент из очереди
            q.pop();
            cout << v << " ";

            // Добавляем в очередь всех непосещенных соседей
            for (int u : adj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                }
            }
        }
        cout << endl;
    }

    // Поиск компонент связности
    void findComponents() {
        vector<bool> visited(V, false);
        int count = 0;
        cout << "Компоненты связности:" << endl;

        // Перебираем все вершины. Если вершина не посещена — начинаем новую компоненту
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                count++;
                cout << "Компонента " << count << ": ";
                DFS_util(i, visited);
                cout << endl;
            }
        }
        cout << "Всего компонент: " << count << "\n\n";
    }

    // Поиск кратчайшего пути в невзвешенном графе с помощью BFS
    void shortestPath(int start, int end) {
        vector<int> dist(V, -1); // массив расстояний (-1 означает, что не посещали)
        vector<int> prev(V, -1); // массив предков (чтобы потом восстановить путь)
        queue<int> q;

        dist[start] = 0; // расстояние до старта равно 0
        q.push(start);

        // Стандартный BFS
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            if (v == end) break; // если дошли до цели, дальше искать нет смысла

            for (int u : adj[v]) {
                if (dist[u] == -1) { // если соседа еще не посещали
                    dist[u] = dist[v] + 1; // расстояние на 1 больше
                    prev[u] = v;           // запоминаем, откуда пришли
                    q.push(u);
                }
            }
        }

        if (dist[end] == -1) {
            cout << "Пути от " << start << " до " << end << " не существует." << endl;
            return;
        }

        // Восстановление пути "с конца": идем от end к start по массиву prev
        vector<int> path;
        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end()); // разворачиваем, чтобы путь был от start к end

        cout << "Кратчайший путь от " << start << " до " << end << ": ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << " (длина: " << dist[end] << ")" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    // 1. Создаем граф (7 вершин, 0-6)
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(4, 3);
    g.addEdge(5, 0);
    g.addEdge(5, 4);
    g.addEdge(6, 4);

    // 2. Выполняем обходы графа
    g.DFS(0);
    g.BFS(0);
    cout << endl;

    // 3. Находим все компоненты связности
    g.findComponents();

    // 4. Ищем кратчайший путь (от вершины 5 до 2)
    g.shortestPath(5, 2);

    return 0;
}