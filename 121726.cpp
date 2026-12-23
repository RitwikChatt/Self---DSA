#include<bits/stdc++.h>
using namespace std;

int minTrioDegree(int n, vector<vector<int>>& edges) {
    vector<vector<int>> adjMat(n + 1, vector<int>(n + 1));
    map<int, int> numAdjNodes;

    for(auto edge : edges) {
        int u = edge[0], v = edge[1];

        adjMat[u][v] = 1, adjMat[v][u] = 1;

        numAdjNodes[u]++, numAdjNodes[v]++;
    }

    int degree = INT_MAX;

    for(auto edge : edges) {
        int u = edge[0], v = edge[1];

        for(int w = 1; w <= n; w++) {
            if(!adjMat[u][w] or !adjMat[w][v]) continue;

            degree = min(degree, numAdjNodes[u] + numAdjNodes[v] + numAdjNodes[w] - 6);
        }
    }

    return degree == INT_MAX ? -1 : degree;
}

void allPathsSourceTargetHelper(int node, vector<int>& path, vector<vector<int>>& allPaths, vector<vector<int>>& graph, int n) {
    if(node == n - 1) {
        allPaths.push_back(path);
        return;
    }

    for(auto nbr : graph[node]) {
        path.push_back(nbr);
        
        allPathsSourceTargetHelper(nbr, path, allPaths, graph, n);

        path.pop_back();
    }
}

vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
    vector<vector<int>> allPaths;
    vector<int> path = {0};

    allPathsSourceTargetHelper(0, path, allPaths, graph, graph.size());

    return allPaths;
}

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

void numEnclaveshelperBFS(int _r, int _c, vector<vector<int>>& grid) {
    queue<pair<int, int>> q;

    q.push({_r, _c});
    grid[_r][_c] = 0;

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nc >= 0 and nr < grid.size() and nc < grid[0].size() and grid[nr][nc]) {
                q.push({nr, nc});
                grid[nr][nc] = 0;
            }
        }
    }
}

int numEnclaves(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();

    vector<vector<int>> _grid(m + 2, vector<int>(n + 2, 1));

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            _grid[i + 1][j + 1] = grid[i][j];
        }
    }

    for(int j = 1; j <= n; j++) {
        if(_grid[0][j]) {
            numEnclaveshelperBFS(0, j, _grid);
        }

        if(_grid[m + 1][j]) {
            numEnclaveshelperBFS(m + 1, j, _grid);
        }
    }

    for(int i = 1; i <= m; i++) {
        if(_grid[i][0]) {
            numEnclaveshelperBFS(i, 0, _grid);
        }

        if(_grid[i][n + 1]) {
            numEnclaveshelperBFS(i, n + 1, _grid);
        }
    }    

    int count = 0;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            count += _grid[i][j];
        }
    }

    return count;
}

int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
    vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

    for(int i = 0; i < n; i++) dist[i][i] = 0;

    for(auto edge : edges) {
        int u = edge[0], v = edge[1], wt = edge[2];

        dist[u][v] = wt, dist[v][u] = wt;
    }

    for(int k = 0; k < n; k++) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                if(dist[i][k] != INT_MAX and dist[k][j] != INT_MAX) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    int minNeighBouringCities = INT_MAX, ans;

    for(int i = 0; i < n; i++) {
        int neighbouringcities = 0;
        
        for(int j = 0; j < n; j++) {
            if(i == j) continue;

            neighbouringcities += (dist[i][j] <= distanceThreshold);
        }

        if(neighbouringcities <= minNeighBouringCities) {
            minNeighBouringCities = neighbouringcities;
            ans = i;
        }
    }

    return ans;
}

int largestIsland(vector<vector<int>>& grid) {
    
}

int main() {
    vector<vector<int>> grid = {{1, 0}, {0, 1}};

    cout << largestIsland(grid) << endl;
    return 0;
}