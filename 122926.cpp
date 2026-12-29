#include<bits/stdc++.h>
using namespace std;

int timer = 1;

void criticalConnectionsHelper(int node, int parent, vector<int> adjList[], 
    vector<bool>& visited, vector<int>& tin, vector<int>& low, vector<vector<int>>& bridges) {

        visited[node] = true;

        tin[node] = low[node] = timer++;

        for(auto neighbour : adjList[node]) {
            if(neighbour == parent) continue;

            if(!visited[neighbour]) {
                criticalConnectionsHelper(neighbour, node, adjList, visited, tin, low, bridges);

                if(low[neighbour] > tin[node]) {
                    bridges.push_back({node, neighbour});
                }

            }

            low[node] = min(low[node], low[neighbour]);
        }
}

vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
    vector<int> adjList[n];

    for(auto connection : connections) {
        int u = connection[0], v = connection[1];

        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    vector<bool> visited(n);
    vector<int> tin(n), low(n);

    vector<vector<int>> bridges;

    criticalConnectionsHelper(0, -1, adjList, visited, tin, low, bridges);

    return bridges;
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

    int getSize(int node) {
        return this->size[node];
    }
};

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

int maxAreaOfIslandUSINGDSU(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();

    DisjointSet* ds = new DisjointSet(m * n);

    for(int r = 0; r < m; r++) {
        for(int c = 0; c < n; c++) {
            if(!grid[r][c]) continue;

            for(int i = 0; i < 4; i++) {
                int nr = r + dr[i], nc = c + dc[i];

                if(nr >= 0 and nr < m and nc >= 0 and nc < n and grid[nr][nc]) {
                    ds->unite(n * r + c, n * nr + nc);
                }
            }
        }
    }

    int maxArea = 0;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(!grid[i][j]) continue;

            maxArea = max(maxArea, ds->getSize(n * i + j));
        }
    }

    return maxArea;
}

void maxAreaOfIslandHelperDFS(int r, int c, int& area, vector<vector<int>>& grid) {
    if(r < 0 or r >= grid.size() or c < 0 or c >= grid[0].size() or !grid[r][c]) return;

    grid[r][c] = 0;
    area++;

    for(int i = 0; i < 4; i++) {
        int nr = r + dr[i], nc = c + dc[i];

        maxAreaOfIslandHelperDFS(nr, nc, area, grid);
    }
}

int maxAreaOfIslandUSINGDFS(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), maxArea = 0;

    for(int r = 0; r < m; r++) {
        for(int c = 0; c < n; c++) {
            if(!grid[r][c]) continue;

            int area = 0;

            maxAreaOfIslandHelperDFS(r, c, area, grid);

            maxArea = max(maxArea, area);
        }
    }

    return maxArea;
}

int maxAreaOfIslandHelperBFS(int r0, int c0, vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), area = 0;

    queue<pair<int, int>> q;

    q.push({r0, c0});
    grid[r0][c0] = 0;
    area++;

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and grid[nr][nc]) {
                q.push({nr, nc});
                grid[nr][nc] = 0;
                area++;
            }
        }
    }

    return area;
}

int maxAreaOfIslandUSINGBFS(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), maxArea = 0;

    for(int r = 0; r < m; r++) {
        for(int c = 0; c < n; c++) {
            if(!grid[r][c]) continue;

            maxArea = max(maxArea, maxAreaOfIslandHelperBFS(r, c, grid));
        }
    }

    return maxArea;
}

vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
    int m = image.size(), n = image[0].size();

    vector<vector<bool>> visited(m, vector<bool>(n));

    queue<pair<int, int>> q;

    q.push({sr, sc});
    visited[sr][sc] = true;

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and !visited[nr][nc] 
                and (image[nr][nc] == image[r][c])) {
                q.push({nr, nc});
                visited[nr][nc] = true;
            }
        }
    }

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(visited[i][j]) {
                image[i][j] = color;
            }
        }
    }

    return image;
}

void solve(vector<vector<char>>& board) {
    
}

int main() {
    vector<vector<char>> board = {{'X', 'X', 'X', 'X'}, {'X', 'O', 'O', 'X'}, {'X', 'X', 'O', 'X'}, {'X', 'O', 'X', 'X'}};

    solve(board);

    for(auto x : board) {
        for(auto y : x) cout << y << ' ';
        cout << endl;
    }
    return 0;
}