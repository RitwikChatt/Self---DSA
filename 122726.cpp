#include<bits/stdc++.h>
using namespace std;

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

int minimumEffortPath(vector<vector<int>>& heights) {
    int rows = heights.size(), columns = heights[0].size();

    vector<vector<int>> effort(rows, vector<int>(columns, INT_MAX));
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;

    pq.push({0, 0, 0});
    effort[0][0] = 0;

    while(!pq.empty()) {
        auto [e, r, c] = pq.top();
        pq.pop();

        if(e > effort[r][c]) continue;

        if(r == rows - 1 and c == columns - 1) return e;

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < rows and nc >= 0 and nc < columns) {
                int newEffort = max(e, abs(heights[nr][nc] - heights[r][c]));

                if(newEffort < effort[nr][nc]) {
                    effort[nr][nc] = newEffort;
                    pq.push({effort[nr][nc], nr, nc});
                }
            }
        }
    }

    return 0;
}

void findItineraryHelper(string airport, vector<string>& itinerary, 
    map<string, priority_queue<string, vector<string>, greater<>>>& adjList) {

        while(!adjList[airport].empty()) {
            string nextAirport = adjList[airport].top();
            adjList[airport].pop();

            findItineraryHelper(nextAirport, itinerary, adjList);
        }

        itinerary.push_back(airport);
}

vector<string> findItinerary(vector<vector<string>>& tickets) {
    map<string, priority_queue<string, vector<string>, greater<>>> adjList;

    for(auto ticket : tickets) {
        string from = ticket[0], to = ticket[1];

        adjList[from].push(to);
    }

    vector<string> itinerary;

    findItineraryHelper("JFK", itinerary, adjList);

    reverse(itinerary.begin(), itinerary.end());

    return itinerary;
}

int shortestPathLength(vector<vector<int>>& graph) {
    int n = graph.size();

    map<int, vector<int>> adjList;

    for(int u = 0; u < n; u++) {
        for(int v : graph[u]) {
            adjList[u].push_back(v);
            adjList[v].push_back(u);
        }
    }

    vector<vector<bool>> visited(n, vector<bool>(1 << n));
    queue<tuple<int, int, int>> q;

    for(int node = 0; node < n; node++) {
        int mask = 1 << node;

        visited[node][mask] = true;
        q.push({node, mask, 0});
    }

    int shortestPathLen = INT_MAX;

    while(!q.empty()) {
        auto [node, mask, step] = q.front();
        q.pop();

        if(mask == (1 << n) - 1) {
            shortestPathLen = min(shortestPathLen, step);
        }

        for(auto neighbour : adjList[node]) {
            int newMask = mask | (1 << neighbour);
            
            if(!visited[neighbour][newMask]) {
                visited[neighbour][newMask] = true;
                q.push({neighbour, newMask, step + 1});
            }
        }
    }

    return shortestPathLen;
}

vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
    
}

int main() {
    int n = 4;
    vector<vector<int>> connections = {{0, 1}, {1, 2}, {2, 0}, {1, 3}};
    
    for(auto x : criticalConnections(n, connections)) {
        for(auto y : x) cout << y << ' ';
        cout << endl;
    }
    return 0;
}