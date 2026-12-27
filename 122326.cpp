#include<bits/stdc++.h>
using namespace std;

int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    map<int, vector<pair<int, int>>> adjList;

    for(auto time : times) {
        int u = time[0], v = time[1], w = time[2];

        adjList[u].push_back({v, w});
    }

    vector<int> dist(n + 1, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

    dist[k] = 0;
    pq.push({0, k});

    while(!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if(d > dist[node]) continue;

        for(auto &[neighbour, wt] : adjList[node]) {
            if(d + wt < dist[neighbour]) {
                dist[neighbour] = d + wt;
                pq.push({dist[neighbour], neighbour});
            }
        }
    }

    int minTime = INT_MIN;

    for(int i = 1; i <= n; i++) minTime = max(minTime, dist[i]);

    return minTime == INT_MAX ? -1 : minTime;
}

int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    
}

int main() {
    string beginWord = "hit", endWord = "cog";
    vector<string> wordList = {"hot", "dot", "dog", "lot", "log", "cog"};
    
    cout << ladderLength(beginWord, endWord, wordList) << endl;
    return 0;
}