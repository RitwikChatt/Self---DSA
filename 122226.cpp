#include<bits/stdc++.h>
using namespace std;

const vector<int> dr = {-1, 0, 1, 0, -1, 1, 1, -1}, dc = {0, 1, 0, -1, 1, 1, -1, -1};

int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
    if(grid[0][0]) return -1;

    int m = grid.size(), n = grid[0].size();

    queue<tuple<int, int, int>> q;

    q.push({0, 0, 1});
    grid[0][0] = 1;

    while(!q.empty()) {
        auto [r, c, level] = q.front();
        q.pop();

        if(r == m - 1 and c == n - 1) {
            return level;
        }

        for(int i = 0; i < 8; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and !grid[nr][nc]) {
                q.push({nr, nc, level + 1});
                grid[nr][nc] = 1;
            }
        }
    }

    return -1;
}

vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size();

    vector<vector<bool>> visited(m, vector<bool>(n));
    queue<tuple<int, int, int>> q;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(mat[i][j]) continue;

            q.push({i, j, 0});
            visited[i][j] = true;
        }
    }

    vector<vector<int>> dist(m, vector<int>(n));

    while(!q.empty()) {
        auto [r, c, steps] = q.front();
        q.pop();

        dist[r][c] = steps;

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and !visited[nr][nc]) {
                q.push({nr, nc, steps + 1});
                visited[nr][nc] = true;
            }
        }
    }

    return dist;
}

vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
    int m = isWater.size(), n = isWater[0].size();

    vector<vector<bool>> visited(m, vector<bool>(n));
    queue<tuple<int, int, int>> q;

    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            if(!isWater[i][j]) continue;

            q.push({i, j, 0});
            visited[i][j] = true;
        }
    }

    vector<vector<int>> height (m, vector<int>(n));

    while(!q.empty()) {
        auto [r, c, steps] = q.front();
        q.pop();

        height[r][c] = steps;

        for(int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if(nr >= 0 and nr < m and nc >= 0 and nc < n and !visited[nr][nc]) {
                q.push({nr, nc, steps + 1});
                visited[nr][nc] = true;
            }
        }
    }

    return height;
}

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    map<int, vector<int>> adjList;
    vector<int> indegree(numCourses);

    for(auto prerequisite : prerequisites) {
        int a = prerequisite[0], b = prerequisite[1];

        adjList[b].push_back(a);
        indegree[a]++;
    }

    queue<int> q;
    vector<int> topoSort;

    for(int i = 0; i < numCourses; i++) {
        if(indegree[i]) continue;

        q.push(i);
        topoSort.push_back(i);
    }

    while(!q.empty()) {
        auto node = q.front();
        q.pop();

        for(auto neighbour : adjList[node]) {
            indegree[neighbour]--;
            
            if(!indegree[neighbour]) {
                q.push(neighbour);
                topoSort.push_back(neighbour);
            }
        }
    }

    return topoSort.size() == numCourses;
}

vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
    map<int, vector<int>> adjList;
    vector<int> indegree(numCourses);

    for(auto prerequisite : prerequisites) {
        int a = prerequisite[0], b = prerequisite[1];

        adjList[b].push_back(a);
        indegree[a]++;
    }

    queue<int> q;
    vector<int> toposort;

    for(int i = 0; i < numCourses; i++) {
        if(indegree[i]) continue;

        q.push(i);
        toposort.push_back(i);
    }

    while(!q.empty()) {
        auto node = q.front();
        q.pop();

        for(auto neighbour : adjList[node]) {
            indegree[neighbour]--;

            if(!indegree[neighbour]) {
                q.push(neighbour);
                toposort.push_back(neighbour);
            }
        }
    }

    return toposort.size() == numCourses ? toposort : vector<int>{};
}

class DisjointSet {
    private:
    vector<int> parent, size;

    public:
    DisjointSet(int n) {
        this->size.resize(n + 1, 1);
        this->parent.resize(n + 1);

        for(int i = 0; i <= n; i++) this->parent[i] = i;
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

vector<int> findRedundantConnection(vector<vector<int>>& edges) {
    int n = edges.size();

    DisjointSet* ds = new DisjointSet(n);

    for(auto edge : edges) {
        int u = edge[0], v = edge[1];

        if(ds->find(u) != ds->find(v)) {
            ds->unite(u, v);
        } else {
            return edge;
        }
    }

    return {-1, -1};
}

vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
    int counter = 0;

    map<string, int> emailIDToNodeIDMapping;

    for(int i = 0; i < accounts.size(); i++) {
        for(int j = 1; j < accounts[i].size(); j++) {
            if(emailIDToNodeIDMapping.count(accounts[i][j])) continue;

            emailIDToNodeIDMapping[accounts[i][j]] = counter++;
        }
    }

    int n = emailIDToNodeIDMapping.size();

    DisjointSet* ds = new DisjointSet(n);

    for(int i = 0; i < accounts.size(); i++) {
        for(int j = 2; j < accounts[i].size(); j++) {
            ds->unite(emailIDToNodeIDMapping[accounts[i][1]], emailIDToNodeIDMapping[accounts[i][j]]);
        }
    }

    map<int, string> groupNumberToNameMapping, nodeIDToEmailIDMapping;

    for(int i = 0; i < accounts.size(); i++) {
        groupNumberToNameMapping[emailIDToNodeIDMapping[accounts[i][1]]] = accounts[i][0];
    }

    for(auto [emailID, nodeID] : emailIDToNodeIDMapping) {
        nodeIDToEmailIDMapping[nodeID] = emailID;
    }

    map<int, vector<int>> mergedAccounts;

    for(int i = 0; i < n; i++) {
        mergedAccounts[ds->find(i)].push_back(i);
    }

    vector<vector<string>> ans;

    for(auto [groupID, emailIDS] : mergedAccounts) {
        vector<string> nameEmailIDS = {groupNumberToNameMapping[groupID]};

        for(auto emailID : emailIDS) nameEmailIDS.push_back(nodeIDToEmailIDMapping[emailID]);

        sort(nameEmailIDS.begin() + 1, nameEmailIDS.end());

        ans.push_back(nameEmailIDS);
    }

    return ans;
}

int main() {
    
    return 0;
}