
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

void dijkstra(vector<vector<pair<int, int> > >& graph, int source) {
    int n = graph.size();

    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);

    priority_queue<pair<int, int>,
        vector<pair<int, int> >,
        greater<pair<int, int> > > pq;

    dist[source] = 0;
    pq.push(make_pair(0, source));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d != dist[u])
            continue;

        for (int i = 0; i < graph[u].size(); i++) {
            int v = graph[u][i].first;
            int weight = graph[u][i].second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    cout << "SHORTEST ROUTES FROM " << source << endl;

    for (int i = 0; i < n; i++) {
        cout << "To " << i << ": ";

        if (dist[i] == INT_MAX) {
            cout << "Unreachable\n";
            continue;
        }

        cout << "Distance = " << dist[i] << ", Route = ";

        vector<int> path;
        int current = i;

        while (current != -1) {
            path.push_back(current);
            current = parent[current];
        }

        reverse(path.begin(), path.end());

        for (int j = 0; j < path.size(); j++) {
            cout << path[j];
            if (j < path.size() - 1)
                cout << " -> ";
        }

        cout << endl;
    }
}

// Kahn's topological sorting
void topologicalSort(vector<vector<int> >& graph) {
    int n = graph.size();
    vector<int> indegree(n, 0);

    for (int u = 0; u < n; u++) {
        for (int v : graph[u])
            indegree[v]++;
    }

    queue<int> q;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    vector<int> order;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int v : graph[u]) {
            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (order.size() != n) {
        cout << "Cycle detected! No valid course order.\n";
    } else {
        cout << "Course order: ";

        for (int i = 0; i < order.size(); i++)
            cout << order[i] << " ";

        cout << endl;
    }
}

int main() {
    // Weighted graph
    vector<vector<pair<int, int> > > graph(5);

    graph[0].push_back(make_pair(1, 10));
    graph[0].push_back(make_pair(2, 3));
    graph[1].push_back(make_pair(2, 1));
    graph[1].push_back(make_pair(3, 2));
    graph[2].push_back(make_pair(1, 4));
    graph[2].push_back(make_pair(3, 8));
    graph[2].push_back(make_pair(4, 2));
    graph[3].push_back(make_pair(4, 7));
    graph[4].push_back(make_pair(3, 9));

    cout << "DIJKSTRA ALGORITHM\n";
    dijkstra(graph, 0);

    // Course prerequisite graph
    // An edge u -> v means u must be completed before v.
    cout << "\nTOPOLOGICAL SORT\n";

    vector<vector<int> > courses(6);

    courses[0].push_back(2);
    courses[0].push_back(3);
    courses[1].push_back(3);
    courses[2].push_back(4);
    courses[3].push_back(4);
    courses[4].push_back(5);

    topologicalSort(courses);

    // Test cycle detection
    cout << "\nCYCLE TEST\n";

    vector<vector<int> > cyclic(3);
    cyclic[0].push_back(1);
    cyclic[1].push_back(2);
    cyclic[2].push_back(0);

    topologicalSort(cyclic);

    return 0;
}




