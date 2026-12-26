
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

void addEdge(vector<vector<int> >& adj, int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

void BFS(vector<vector<int> >& adj, int start) {
    vector<int> visited(adj.size(), 0);
    vector<int> dist(adj.size(), -1);
    queue<int> q;

    visited[start] = 1;
    dist[start] = 0;
    q.push(start);

    cout << "BFS: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    cout << "\nDistances from " << start << ": ";
    for (int i = 0; i < dist.size(); i++)
        cout << i << "=" << dist[i] << " ";
    cout << endl;
}

void recursiveDFS(vector<vector<int> >& adj,
                  vector<int>& visited, int u) {
    visited[u] = 1;
    cout << u << " ";

    for (int v : adj[u]) {
        if (!visited[v])
            recursiveDFS(adj, visited, v);
    }
}

void iterativeDFS(vector<vector<int> >& adj, int start) {
    vector<int> visited(adj.size(), 0);
    stack<int> s;
    s.push(start);

    cout << "Iterative DFS: ";

    while (!s.empty()) {
        int u = s.top();
        s.pop();

        if (visited[u])
            continue;

        visited[u] = 1;
        cout << u << " ";

        for (int i = adj[u].size() - 1; i >= 0; i--) {
            int v = adj[u][i];
            if (!visited[v])
                s.push(v);
        }
    }
    cout << endl;
}

void countComponents(vector<vector<int> >& adj) {
    vector<int> visited(adj.size(), 0);
    int count = 0;

    for (int i = 0; i < adj.size(); i++) {
        if (!visited[i]) {
            count++;
            recursiveDFS(adj, visited, i);
            cout << endl;
        }
    }

    cout << "Connected components: " << count << endl;
}

// Directed graph cycle detection
bool cycleDFS(vector<vector<int> >& graph,
              vector<int>& color, int u) {
    color[u] = 1;

    for (int v : graph[u]) {
        if (color[v] == 1)
            return true;

        if (color[v] == 0 && cycleDFS(graph, color, v))
            return true;
    }

    color[u] = 2;
    return false;
}

int main() {
    int n = 6;

    vector<vector<int> > adj(n);
    addEdge(adj, 0, 1);
    addEdge(adj, 0, 2);
    addEdge(adj, 1, 3);
    addEdge(adj, 2, 3);
    addEdge(adj, 4, 5);

    // Adjacency list
    cout << "ADJACENCY LIST\n";
    for (int i = 0; i < n; i++) {
        cout << i << ": ";
        for (int v : adj[i])
            cout << v << " ";
        cout << endl;
    }

    // Adjacency matrix
    cout << "\nADJACENCY MATRIX\n";
    int matrix[6][6] = {};

    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) {
            matrix[u][v] = 1;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }

    // BFS
    cout << "\nBREADTH FIRST SEARCH\n";
    BFS(adj, 0);

    // Recursive DFS
    cout << "\nRECURSIVE DFS: ";
    vector<int> visited(n, 0);
    recursiveDFS(adj, visited, 0);
    cout << endl;

    // Iterative DFS
    iterativeDFS(adj, 0);

    // Connected components
    cout << "\nCONNECTED COMPONENTS\n";
    countComponents(adj);

    // Directed cycle test
    cout << "\nDIRECTED CYCLE DETECTION\n";
    vector<vector<int> > directed(4);
    directed[0].push_back(1);
    directed[1].push_back(2);
    directed[2].push_back(0);
    directed[2].push_back(3);

    vector<int> color(4, 0);
    bool hasCycle = false;

    for (int i = 0; i < 4; i++) {
        if (color[i] == 0 && cycleDFS(directed, color, i)) {
            hasCycle = true;
            break;
        }
    }

    cout << (hasCycle ? "Cycle found" : "No cycle") << endl;

    return 0;
}



