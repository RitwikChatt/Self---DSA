#include<bits/stdc++.h>
using namespace std;

int maxStudents2DDP(vector<vector<char>>& seats) {
    int m = seats.size(), n = seats[0].size();

    vector<vector<int>> dp(m, vector<int>(1 << n));

    int goodMask = 0;

    for(int j = 0; j < n; j++) {
        if(seats[0][j] == '.') {
            goodMask |= 1 << j;
        }
    }

    for(int mask = 0; mask < (1 << n); mask++) {
        if(!(mask & (mask >> 1)) and ((mask & goodMask) == mask)) {
            dp[0][mask] = __builtin_popcount(mask);
        }
    }

    for(int i = 1; i < m; i++) {
        int goodMask = 0;

        for(int j = 0; j < n; j++) {
            if(seats[i][j] == '.') {
                goodMask |= 1 << j;
            }
        }

        for(int mask = 0; mask < (1 << n); mask++) {
            if(((mask & goodMask) == mask) and !(mask & (mask >> 1))) {
                for(int prevMask = 0; prevMask < (1 << n); prevMask++) {
                    if(!(mask & (prevMask >> 1)) and !(mask & (prevMask << 1))) {
                        dp[i][mask] = max(dp[i][mask], dp[i - 1][prevMask]);
                    }
                }

                dp[i][mask] += __builtin_popcount(mask);
            }
        }
    }

    return *max_element(dp[m - 1].begin(), dp[m - 1].end());
}

int maxStudents1DDP(vector<vector<char>>& seats) {
    int m = seats.size(), n = seats[0].size();

    vector<int> prev(1 << n);

    int goodMask = 0;

    for(int j = 0; j < n; j++) {
        if(seats[0][j] == '.') {
            goodMask |= 1 << j;
        }
    }

    for(int mask = 0; mask < (1 << n); mask++) {
        if(!(mask & (mask >> 1)) and ((mask & goodMask) == mask)) {
            prev[mask] = __builtin_popcount(mask);
        }
    }

    for(int i = 1; i < m; i++) {
        int goodMask = 0;

        for(int j = 0; j < n; j++) {
            if(seats[i][j] == '.') {
                goodMask |= 1 << j;
            }
        }

        vector<int> curr(1 << n);

        for(int mask = 0; mask < (1 << n); mask++) {
            if(((mask & goodMask) == mask) and !(mask & (mask >> 1))) {
                for(int prevMask = 0; prevMask < (1 << n); prevMask++) {
                    if(!(mask & (prevMask >> 1)) and !(mask & (prevMask << 1))) {
                        curr[mask] = max(curr[mask], prev[prevMask]);
                    }
                }

                curr[mask] += __builtin_popcount(mask);
            }
        }

        prev = curr;
    }

    return *max_element(prev.begin(), prev.end());
}

int countArrangement(int n) {
    vector<int> dp(1 << n);

    dp[0] = 1;

    for(int mask = 0; mask < (1 << n); mask++) {
        int pos = __builtin_popcount(mask) + 1;

        for(int num = 1; num <= n; num++) {
            if(mask & (1 << (num - 1)) or (num % pos and pos % num)) continue;

            dp[mask | (1 << (num - 1))] += dp[mask];
        }
    }

    return dp[(1 << n) - 1];
}

int minTrioDegree(int n, vector<vector<int>>& edges) {
    vector<vector<int>> adjMat(n + 1, vector<int>(n + 1));

    vector<int> numAdjNodes(n + 1);

    for(auto edge : edges) {
        int u = edge[0], v = edge[1];

        adjMat[u][v] = 1, adjMat[v][u] = 1;

        numAdjNodes[u]++, numAdjNodes[v]++;
    }

    int degree = INT_MAX;

    for(auto edge : edges) {
        int nodeA = edge[0], nodeB = edge[1];

        for(int nodeC = 1; nodeC <= n; nodeC++) {
            if(nodeC == nodeA or nodeC == nodeB) continue;

            if(adjMat[nodeA][nodeC] and adjMat[nodeC][nodeB]) {
                degree = min(degree, numAdjNodes[nodeA] + numAdjNodes[nodeB] + numAdjNodes[nodeC] - 6);
            }
        }
    }

    return degree == INT_MAX ? -1 : degree;
}

vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
    
}

int main() {
    vector<vector<int>> graph = {{4, 3, 1}, {3, 2, 4}, {3}, {4}, {}};

    for(auto x : allPathsSourceTarget(graph)) {
        for(auto y : x) {
            cout << y << ' ';
        }
        cout << endl;
    }

    return 0;
}