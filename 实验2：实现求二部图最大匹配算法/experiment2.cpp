#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

const int MAX_N = 500; // 最大顶点数
vector<int> adj[MAX_N]; // 邻接表
int matchL[MAX_N]; // 左侧顶点的匹配结果
int matchR[MAX_N]; // 右侧顶点的匹配结果
bool vis[MAX_N]; // 访问标记

// 寻找增广路的DFS函数
bool dfs(int u) {
    for (int v : adj[u]) {
        if (!vis[v]) {
            vis[v] = true;
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
    }
    return false;
}

// 匈牙利算法主函数
int hungarian(int nL, int nR) {
    memset(matchL, -1, sizeof(matchL));
    memset(matchR, -1, sizeof(matchR));

    int maxMatch = 0;
    for (int u = 0; u < nL; ++u) {
        memset(vis, false, sizeof(vis));
        if (dfs(u)) {
            maxMatch++;
        }
    }
    return maxMatch;
}

int main() {
    int nL, nR, edges;
    cout << "Enter the number of vertices on the left side, right side, and the number of edges: ";
    cin >> nL >> nR >> edges;

    cout << "Enter each edge (left vertex right vertex):" << endl;
    for (int i = 0; i < edges; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v); // 构造邻接表
    }

    int maxMatch = hungarian(nL, nR);
    cout << "The maximum matching is: " << maxMatch << endl;

    return 0;
}
