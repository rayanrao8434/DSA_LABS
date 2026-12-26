
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <climits>
#include <algorithm>
using namespace std;

struct Village {
    int id;
    int demand;
    int priority;
    int deadline;
};

vector<Village> villages;
vector<vector<pair<int, int> > > roads;
unordered_map<int, int> villageIndex;

// Add a village
void addVillage(int id, int demand, int priority, int deadline) {
    Village v;
    v.id = id;
    v.demand = demand;
    v.priority = priority;
    v.deadline = deadline;

    villageIndex[id] = villages.size();
    villages.push_back(v);
    roads.resize(villages.size());
}

// Add a road
void addRoad(int u, int v, int distance) {
    int a = villageIndex[u];
    int b = villageIndex[v];

    roads[a].push_back(make_pair(b, distance));
    roads[b].push_back(make_pair(a, distance));
}

// Close a road
void closeRoad(int u, int v) {
    int a = villageIndex[u];
    int b = villageIndex[v];

    for (int i = 0; i < roads[a].size(); i++) {
        if (roads[a][i].first == b) {
            roads[a].erase(roads[a].begin() + i);
            break;
        }
    }

    for (int i = 0; i < roads[b].size(); i++) {
        if (roads[b][i].first == a) {
            roads[b].erase(roads[b].begin() + i);
            break;
        }
    }
}

// Dijkstra shortest path
void dijkstra(int source, vector<int>& dist,
              vector<int>& parent) {

    int n = roads.size();

    dist.assign(n, INT_MAX);
    parent.assign(n, -1);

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

        for (int i = 0; i < roads[u].size(); i++) {
            int v = roads[u][i].first;
            int weight = roads[u][i].second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;

                pq.push(make_pair(dist[v], v));
            }
        }
    }
}

// Display shortest route
void printPath(int destination, vector<int>& parent) {
    vector<int> path;

    int current = destination;

    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    reverse(path.begin(), path.end());

    for (int i = 0; i < path.size(); i++) {
        cout << villages[path[i]].id;

        if (i < path.size() - 1)
            cout << " -> ";
    }
}

// Route planning
void planRoute(int capacity) {
    int depot = villageIndex[0];
    int current = depot;

    int load = 0;
    int totalDistance = 0;
    int currentTime = 0;

    vector<int> visited(villages.size(), 0);

    visited[depot] = 1;

    cout << "\nCOLLECTION ROUTE\n";
    cout << "Starting at depot 0\n";

    while (true) {
        vector<int> dist, parent;

        dijkstra(current, dist, parent);

        int selected = -1;
        int bestPriority = -1;
        int bestDistance = INT_MAX;

        // Select highest-priority feasible village
        for (int i = 0; i < villages.size(); i++) {
            if (visited[i] || i == depot)
                continue;

            if (load + villages[i].demand > capacity)
                continue;

            if (dist[i] == INT_MAX)
                continue;

            if (currentTime + dist[i] > villages[i].deadline)
                continue;

            if (villages[i].priority > bestPriority ||
                (villages[i].priority == bestPriority &&
                 dist[i] < bestDistance)) {

                selected = i;
                bestPriority = villages[i].priority;
                bestDistance = dist[i];
            }
        }

        if (selected == -1)
            break;

        cout << "\nNext village: " << villages[selected].id;
        cout << "\nShortest route: ";
        printPath(selected, parent);

        cout << "\nDistance: " << dist[selected] << " km\n";

        totalDistance += dist[selected];
        currentTime += dist[selected];
        load += villages[selected].demand;

        cout << "Produce collected: "
             << villages[selected].demand << endl;

        visited[selected] = 1;
        current = selected;
    }

    // Return to depot
    vector<int> dist, parent;
    dijkstra(current, dist, parent);

    if (dist[depot] != INT_MAX) {
        totalDistance += dist[depot];
        currentTime += dist[depot];

        cout << "\nReturn route: ";
        printPath(depot, parent);
        cout << endl;
    } else {
        cout << "\nCannot return to depot: no available route.\n";
    }

    cout << "\nFINAL REPORT\n";
    cout << "Total produce collected: " << load << endl;
    cout << "Vehicle capacity: " << capacity << endl;
    cout << "Total distance: " << totalDistance << " km\n";
    cout << "Estimated travel time: " << currentTime << " hours\n";
    cout << "Fuel cost (10 per km): "
         << totalDistance * 10 << endl;
}

int main() {
    // Create villages
    addVillage(0, 0, 0, 1000);  // Depot
    addVillage(1, 20, 3, 100);
    addVillage(2, 30, 5, 100);
    addVillage(3, 15, 4, 100);
    addVillage(4, 25, 2, 100);
    addVillage(5, 10, 5, 100);

    // Create roads (distance in km)
    addRoad(0, 1, 10);
    addRoad(0, 2, 15);
    addRoad(1, 3, 12);
    addRoad(2, 3, 8);
    addRoad(2, 4, 10);
    addRoad(3, 5, 7);
    addRoad(4, 5, 9);

    cout << "AGRICULTURAL COLLECTION SYSTEM\n";

    // Plan route with vehicle capacity 70
    planRoute(70);

    // Demonstrate road closure
    cout << "\n\nCLOSING ROAD BETWEEN 2 AND 3\n";
    closeRoad(2, 3);

    cout << "Recalculating route after road closure...\n";
    planRoute(70);

    return 0;
}





