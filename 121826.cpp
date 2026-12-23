#include<bits/stdc++.h>
using namespace std;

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
        if(node == this->parent[node]) {
            return node;
        }

        return this->parent[node] = this->find(this->parent[node]);
    }

    void unite(int u, int v) {
        u = this->find(u);
        v = this->find(v);

        if(u == v) return;

        if(this->size[u] < this->size[v]) {
            swap(u, v);
        }

        this->parent[v] = u;
        this->size[u] += this->size[v];
    }

    int groupSize(int node) {
        return this->size[this->find(node)];
    }
};

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

int largestIsland(vector<vector<int>>& grid) {
    int n = grid.size();

    DisjointSet* ds = new DisjointSet(n*n);

    int largestSize = INT_MIN;

    for(int r = 0; r < n; r++) {
        for(int c = 0; c < n; c++) {
            if(!grid[r][c]) continue;

            for(int i = 0; i < 4; i++) {
                int nr = r + dr[i], nc = c + dc[i];

                if(nr >= 0 and nr < n and nc >= 0 and nc < n and grid[nr][nc]) {
                    ds->unite(r * n + c, nr * n + nc);
                }
            }

            largestSize = max(largestSize, ds->groupSize(ds->find(r * n + c)));
        }
    }

    for(int r = 0; r < n; r++) {
        for(int c = 0; c < n; c++) {
            if(grid[r][c]) continue;

            set<int> groups;

            for(int i = 0; i < 4; i++) {
                int nr = r + dr[i], nc = c + dc[i];

                if(nr >= 0 and nr < n and nc >= 0 and nc < n and grid[nr][nc]) {
                    groups.insert(ds->find(nr * n + nc));
                }
            }

            int totalSize = 1;

            for(auto group : groups) {
                totalSize += ds->groupSize(group);
            }

            largestSize = max(largestSize, totalSize);
        }
    }

    return largestSize;
}

class _DisjointSet {
    private:
    unordered_map<int, int> parent, size;

    public:
    _DisjointSet(vector<int>& nodes) {
        for(auto node : nodes) {
            this->parent[node] = node;
            this->size[node] = 1;
        }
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

int removeStones(vector<vector<int>>& stones) {
    int m = INT_MIN, n = INT_MIN;

    for(auto stone : stones) {
        m = max(m, stone[0]), n = max(n, stone[1]);
    }

    m++, n++;

    vector<int> nodes;

    for(auto stone : stones) {
        int r = stone[0], c = stone[1];

        nodes.push_back(r * n + c);
    }

    _DisjointSet* ds = new _DisjointSet(nodes);

    for(int i = 0; i < stones.size(); i++) {
        for(int j = 0; j < stones.size(); j++) {
            if(i == j) continue;

            if(stones[i][0] == stones[j][0] or stones[i][1] == stones[j][1]) {
                ds->unite(n * stones[i][0] + stones[i][1], n * stones[j][0] + stones[j][1]);
            }
        }
    }

    set<int> groups;

    for(auto node : nodes) {
        groups.insert(ds->find(node));
    }

    return stones.size() - groups.size();
}

vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
    
}

int main() {
    vector<vector<int>> heights = {{1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4}};

    for(auto x : pacificAtlantic(heights)) {
        for(auto y : x) {
            cout << y << ' ';
        }
        cout << endl;
    }
    return 0;
}