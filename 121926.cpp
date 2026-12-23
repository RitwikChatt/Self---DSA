#include<bits/stdc++.h>
using namespace std;

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

void pacificAtlanticHelperBFS(int row, int col, vector<vector<int>>& heights, vector<vector<bool>>& visited) {
    queue<pair<int, int>> q;
    q.push({row, col});
    visited[row][col] = true;

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < heights.size() and nc >= 0 and nc < heights[0].size() 
            and !visited[nr][nc] and heights[nr][nc] >= heights[r][c]) {
                q.push({nr, nc});
                visited[nr][nc] = true;
            }
        }
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
    int m = heights.size(), n = heights[0].size();

    vector<vector<bool>> pacific(m, vector<bool>(n)), atlantic(m, vector<bool>(n));

    for(int j = 0; j < n; j++) {
        if(!pacific[0][j]) {
            pacificAtlanticHelperBFS(0, j, heights, pacific);
        }

        if(!atlantic[m - 1][j]) {
            pacificAtlanticHelperBFS(m - 1, j, heights, atlantic);
        }
    }

    for(int i = 0; i < m; i++) {
        if(!pacific[i][0]) {
            pacificAtlanticHelperBFS(i, 0, heights, pacific);
        }

        if(!atlantic[i][n - 1]) {
            pacificAtlanticHelperBFS(i, n - 1, heights, atlantic);
        }
    }

    vector<vector<int>> coordinates;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(pacific[i][j] and atlantic[i][j]) {
                coordinates.push_back({i, j});
            }
        }
    }

    return coordinates;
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

int numIslands(vector<vector<char>>& grid) {
    int m = grid.size(), n = grid[0].size();

    DisjointSet* ds = new DisjointSet(m * n);

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(grid[i][j] == '0') continue;

            int node = i * n + j;

            for(int k = 0; k < 4; k++) {
                int nr = i + dr[k], nc = j + dc[k];

                if(nr >= 0 and nr < m and nc >= 0 and nc < n and grid[nr][nc] == '1') {
                    int neighbour = nr * n + nc;

                    ds->unite(node, neighbour);
                }
            }
        }
    }

    set<int> islands;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(grid[i][j] == '0') continue;

            int node = i * n + j;

            islands.insert(ds->find(node));
        }
    }

    return islands.size();
}

void numIslandsHelperBFS(int row, int col, vector<vector<char>>& grid) {
    int m = grid.size(), n = grid[0].size();

    queue<pair<int, int>> q;
    q.push({row, col});

    while(!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and grid[nr][nc] == '1') {
                grid[nr][nc] = '0';
                q.push({nr, nc});
            }
        }
    }
}

int numIslands2(vector<vector<char>>& grid) {
    int m = grid.size(), n = grid[0].size(), islands = 0;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(grid[i][j] == '1') {
                islands++;
                numIslandsHelperBFS(i, j, grid);
            }
        }
    }

    return islands;
}

int orangesRotting(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size(), freshOranges = 0;

    queue<pair<int, int>> rottenOranges;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(grid[i][j] == 2) {
                rottenOranges.push({i, j});
            } else if(grid[i][j] == 1) {
                freshOranges++;
            }
        }
    }

    int timeElapsed = 0;

    while(!rottenOranges.empty() and freshOranges) {
        int sz = rottenOranges.size();

        for(int i = 0; i < sz; i++) {
            auto [r, c] = rottenOranges.front();
            rottenOranges.pop();

            for(int j = 0; j < 4; j++) {
                int nr = r + dr[j], nc = c + dc[j];

                if(nr >= 0 and nr < m and nc >= 0 and nc < n and grid[nr][nc] == 1) {
                    freshOranges--;
                    grid[nr][nc] = 2;
                    rottenOranges.push({nr, nc});
                }
            }
        }

        timeElapsed++;
    }

    return freshOranges ? -1 : timeElapsed;
}

int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
    
}

int main() {
    vector<vector<int>> grid = {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}};

    cout << shortestPathBinaryMatrix(grid) << endl;
    return 0;
}