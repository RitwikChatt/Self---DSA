#include<bits/stdc++.h>
using namespace std;

int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> availableWords = {wordList.begin(), wordList.end()};

    queue<pair<string, int>> q;

    q.push({beginWord, 1});
    availableWords.erase(beginWord);

    while(!q.empty()) {
        auto [word, step] = q.front();
        q.pop();

        if(word == endWord) return step;

        for(char &ch : word) {
            char orig = ch;

            for(char c = 'a'; c <= 'z'; c++) {
                ch = c;

                if(availableWords.count(word)) {
                    q.push({word, step + 1});
                    availableWords.erase(word);
                }
            }

            ch = orig;
        }
    }

    return 0;
}

class DisjointSet {
    private:
    vector<int> parent, size;

    public:
    DisjointSet(int n) {
        this->size.resize(n, 1);
        this->parent.resize(n);

        for(int i = 0; i < n; i++) this->parent[i] = i;
    }

    int find(int node) {
        if(node == this->parent[node]) return node;

        return this->parent[node] = this->find(this->parent[node]);
    }

    void unite(int u, int v) {
        u = this->find(u);
        v = this->find(v);

        if(u == v) return;

        if(this->size[u] < this->size[v]) swap(u, v);

        this->parent[v] = u;
        this->size[u] += this->size[v];
    }
};

int minCostConnectPoints(vector<vector<int>>& points) {
    int n = points.size();

    vector<tuple<int, int, int>> edges;

    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            edges.push_back({abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]), i, j});
        }
    }

    sort(edges.begin(), edges.end());

    int edgesAdded = 0, cost = 0;

    DisjointSet* ds = new DisjointSet(n);

    for(auto &[wt, u, v] : edges) {
        if(ds->find(u) != ds->find(v)) {
            ds->unite(u, v);
            edgesAdded++;
            cost += wt;
        }

        if(edgesAdded == n - 1) return cost;
    }

    return -1;
}

bool isBipartiteHelper(int node, vector<int>& color, map<int, vector<int>>& adjList) {
    for(auto neighbour : adjList[node]) {

        if(color[neighbour] == -1) {
            color[neighbour] = 1 - color[node];

            if(!isBipartiteHelper(neighbour, color, adjList)) return false;

        } else if(color[neighbour] == color[node]) return false;
    }

    return true;
}

bool isBipartite(vector<vector<int>>& graph) {
    int n = graph.size();

    map<int, vector<int>> adjList;

    for(int node = 0; node < n; node++) {
        for(int neighbour : graph[node]) {
            adjList[node].push_back(neighbour);
        }
    }

    vector<int> color(n, -1);

    for(int node = 0; node < n; node++) {
        if(color[node] == -1) {
            color[node] = 0;
            if(!isBipartiteHelper(node, color, adjList)) {
                return false;
            }
        }
    }

    return true;
}

int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
    map<int, vector<pair<int, int>>> adjList;

    for(auto flight : flights) {
        int from = flight[0], to = flight[1], price = flight[2];

        adjList[from].push_back({to, price});
    }

    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
    vector<vector<int>> price(n, vector<int>(k + 2, INT_MAX));

    pq.push({0, 0, src});
    price[src][0] = 0;

    while(!pq.empty()) {
        auto [p, flights, node] = pq.top();
        pq.pop();

        if(p > price[node][flights]) continue;
        
        for(auto &[neighbour, wt] : adjList[node]) {
            if(flights <= k and p + wt < price[neighbour][flights + 1]) {
                price[neighbour][flights + 1] = p + wt;
                pq.push({price[neighbour][flights + 1], flights + 1, neighbour});
            }
        }
    }

    int minPrice = INT_MAX;

    for(int j = 0; j <= k + 1; j++) {
        minPrice = min(minPrice, price[dst][j]);
    }

    return minPrice == INT_MAX ? -1 : minPrice; 
}

int minimumEffortPath(vector<vector<int>>& heights) {
    
}

int main() {
    vector<vector<int>> heights = {{1, 2, 2}, {3, 8, 2}, {5, 3, 5}};

    cout << minimumEffortPath(heights) << endl;
    return 0;
}