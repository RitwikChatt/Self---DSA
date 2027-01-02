#include<bits/stdc++.h>
using namespace std;

const vector<int> dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1};

void solveHelper(int r, int c, vector<vector<char>>& board) {
    if(r < 0 or r >= board.size() or c < 0 or c >= board[0].size() or board[r][c] != 'O') {
        return;
    }

    board[r][c] = '#';

    for(int i = 0; i < 4; i++) {
        int nr = r + dr[i], nc = c + dc[i];

        solveHelper(nr, nc, board);
    }
}

void solve(vector<vector<char>>& board) {
    int m = board.size(), n = board[0].size();

    for(int c = 0; c < n; c++) {
        solveHelper(0, c, board);
        solveHelper(m - 1, c, board);
    }

    for(int r = 0; r < m; r++) {
        solveHelper(r, 0, board);
        solveHelper(r, n - 1, board);
    }

    for(int r = 0; r < m; r++) {
        for(int c = 0; c < n; c++) {
            if(board[r][c] == 'O') {
                board[r][c] = 'X';
            }

            if(board[r][c] == '#') {
                board[r][c] = 'O';
            }
        }
    }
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

int findCircleNumDSU(vector<vector<int>>& isConnected) {
    int n = isConnected.size();

    DisjointSet* ds = new DisjointSet(n);

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(!isConnected[i][j]) continue;

            ds->unite(i, j);
        }
    }

    int provinces = 0;

    for(int i = 0; i < n; i++) {
        if(i == ds->find(i)) provinces++;
    }

    return provinces;
}

void findCircleNumDFSHelper(int node, vector<vector<int>>& isConnected, vector<bool>& visited) {
    visited[node] = true;

    for(int neighbour = 0; neighbour < isConnected.size(); neighbour++) {
        if(!isConnected[node][neighbour] or visited[neighbour]) continue;

        findCircleNumDFSHelper(neighbour, isConnected, visited);
    }
}

int findCircleNumDFS(vector<vector<int>>& isConnected) {
    int n = isConnected.size(), provinces = 0;

    vector<bool> visited(n);

    for(int node = 0; node < n; node++) {
        if(visited[node]) continue;

        provinces++;
        findCircleNumDFSHelper(node, isConnected, visited);
    }

    return provinces;
}

void findCircleNumHelper(int node, vector<vector<int>>& isConnected, vector<bool>& visited) {
    queue<int> q;

    q.push(node);
    visited[node] = true;

    while(!q.empty()) {
        auto node = q.front();
        q.pop();

        for(int neighbour = 0; neighbour < isConnected.size(); neighbour++) {
            if(!isConnected[node][neighbour] or visited[neighbour]) continue;

            q.push(neighbour);
            visited[neighbour] = true;
        }
    }
}

int findCircleNum(vector<vector<int>>& isConnected) {
    int n = isConnected.size(), provinces = 0;

    vector<bool> visited(n);

    for(int node = 0; node < n; node++) {
        if(visited[node]) continue;

        provinces++;
        findCircleNumHelper(node, isConnected, visited);
    }

    return provinces;
}

int main() {

    return 0;
}