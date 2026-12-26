
#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>
using namespace std;

struct Reading {
    int time;       // Time in minutes
    float temp;
    float humidity;
    float rainfall;
};

int main() {
    unordered_map<int, vector<Reading> > stations;

    // Add sample weather readings
    for (int station = 1; station <= 3; station++) {
        for (int i = 0; i < 24; i++) {
            Reading r;
            r.time = i * 10;
            r.temp = 20 + station * 2 + i % 8;
            r.humidity = 50 + i % 20;
            r.rainfall = i % 3;

            stations[station].push_back(r);
        }
    }

    cout << "WEATHER STATION SYSTEM\n";

    // 1. Insert a new reading
    Reading newReading;
    newReading.time = 240;
    newReading.temp = 35;
    newReading.humidity = 60;
    newReading.rainfall = 0;

    stations[1].push_back(newReading);

    cout << "\nNew reading added to Station 1.\n";

    // 2. Query readings within a time range
    int stationID = 1;
    int startTime = 50;
    int endTime = 100;

    cout << "\nREADINGS FOR STATION " << stationID << endl;

    if (stations.count(stationID)) {
        for (int i = 0; i < stations[stationID].size(); i++) {
            Reading r = stations[stationID][i];

            if (r.time >= startTime && r.time <= endTime) {
                cout << "Time: " << r.time
                     << " Temperature: " << r.temp
                     << " Humidity: " << r.humidity
                     << " Rainfall: " << r.rainfall << endl;
            }
        }
    }

    // 3. Find the K hottest days/readings
    priority_queue<pair<float, int>,
        vector<pair<float, int> >,
        greater<pair<float, int> > > hottest;

    int k = 3;

    for (unordered_map<int, vector<Reading> >::iterator it =
         stations.begin(); it != stations.end(); ++it) {

        for (int i = 0; i < it->second.size(); i++) {
            Reading r = it->second[i];

            hottest.push(make_pair(r.temp, it->first));

            if (hottest.size() > k)
                hottest.pop();
        }
    }

    cout << "\nTOP " << k << " HOTTEST READINGS\n";

    while (!hottest.empty()) {
        cout << "Temperature: " << hottest.top().first
             << " Station: " << hottest.top().second << endl;
        hottest.pop();
    }

    // 4. Find stations with no data in the last hour
    int currentTime = 300;

    cout << "\nSTATIONS WITHOUT DATA IN LAST HOUR\n";

    for (unordered_map<int, vector<Reading> >::iterator it =
         stations.begin(); it != stations.end(); ++it) {

        int lastTime = -1;

        if (!it->second.empty())
            lastTime = it->second.back().time;

        if (currentTime - lastTime > 60)
            cout << "Station " << it->first << endl;
    }

    cout << "\nTotal stations: " << stations.size() << endl;

    return 0;
}




