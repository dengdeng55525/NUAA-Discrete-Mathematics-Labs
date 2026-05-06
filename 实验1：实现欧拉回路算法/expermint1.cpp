#include <iostream>
#include <vector>
#include <stack>
#include <cstring> // 用于 memset
using namespace std;

const int MAX_VERTICES = 100;

// 深度优先搜索用于检查连通性
void dfs(int node, vector<vector<int>>& adjacency, vector<bool>& visited) {
    visited[node] = true; // 标记当前节点为已访问

    for (int neighbor = 1; neighbor < adjacency.size(); neighbor++) {
        if (adjacency[node][neighbor] > 0 && !visited[neighbor]) {
            dfs(neighbor, adjacency, visited); // 递归访问邻接节点
        }
    }
}

// 检查图是否连通（只考虑有边的节点）
bool isConnected(int vertices, vector<vector<int>>& adjacency) {
    vector<bool> visited(vertices + 1, false);

    // 找到第一个有边的节点作为起始点
    int startNode = -1;
    for (int i = 1; i <= vertices; i++) {
        for (int j = 1; j <= vertices; j++) {
            if (adjacency[i][j] > 0) {
                startNode = i;
                break;
            }
        }
        if (startNode != -1) break;
    }

    // 如果没有找到有边的节点，图是空的
    if (startNode == -1) return true;

    // 从第一个有边的节点开始DFS
    dfs(startNode, adjacency, visited);

    // 检查所有有边的节点是否都被访问
    for (int i = 1; i <= vertices; i++) {
        bool hasEdge = false;
        for (int j = 1; j <= vertices; j++) {
            if (adjacency[i][j] > 0) {
                hasEdge = true;
                break;
            }
        }
        if (hasEdge && !visited[i]) return false; // 有边但未访问，图不连通
    }

    return true;
}

// 判断是否为桥边的方法
bool isBridge(int u, int v, vector<vector<int>>& adjacency, int vertices) {
    adjacency[u][v]--;
    adjacency[v][u]--;

    bool connected = isConnected(vertices, adjacency);

    adjacency[u][v]++;
    adjacency[v][u]++;

    return !connected;
}

// 寻找欧拉通路或欧拉回路
void fleuryAlgorithm(int vertices, vector<vector<int>>& adjacency, int startNode) {
    stack<int> pathStack;
    vector<int> result;

    pathStack.push(startNode);

    while (!pathStack.empty()) {
        int current = pathStack.top();

        bool hasEdge = false;

        for (int neighbor = 1; neighbor <= vertices; neighbor++) {
            if (adjacency[current][neighbor] > 0) {
                hasEdge = true;

                // 检查是否为桥
                if (!isBridge(current, neighbor, adjacency, vertices) || adjacency[current][neighbor] == 1) {
                    // 删除边
                    adjacency[current][neighbor]--;
                    adjacency[neighbor][current]--;
                    pathStack.push(neighbor);
                    break;
                }
            }
        }

        if (!hasEdge) {
            result.push_back(current);
            pathStack.pop();
        }
    }

    // 输出完整路径
    cout << "Eulerian Path: ";
    for (size_t i = 0; i < result.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << result[i];
    }
    cout << endl;
}

int main() {
    int vertices, edges, u, v;
    cout << "Enter the number of vertices and edges: ";
    cin >> vertices >> edges;

    vector<vector<int>> adjacency(vertices + 1, vector<int>(vertices + 1, 0));
    vector<int> degree(vertices + 1, 0);

    cout << "Enter the edges (u v):" << endl;
    for (int i = 0; i < edges; i++) {
        cin >> u >> v;
        adjacency[u][v]++;
        adjacency[v][u]++;
        degree[u]++;
        degree[v]++;
    }

    int oddCount = 0, startNode = 1;
    for (int i = 1; i <= vertices; i++) {
        if (degree[i] % 2 != 0) {
            oddCount++;
            startNode = i;
        }
    }

    if (!isConnected(vertices, adjacency)) {
        cout << "Graph is not connected." << endl;
        return 0;
    }

    if (oddCount == 0) {
        cout << "Graph has an Eulerian Circuit." << endl;
    }
    else if (oddCount == 2) {
        cout << "Graph has an Eulerian Path." << endl;
    }
    else {
        cout << "Graph does not have an Eulerian Path or Circuit." << endl;
        return 0;
    }

    fleuryAlgorithm(vertices, adjacency, startNode);

    return 0;
}
