#include<bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int findNumberOfWaysBrute(long long mask, vector<vector<int>> hats) {
    int pos = __builtin_popcount(mask);

    if(pos == hats.size()) {
        return 1;
    }

    int ways = 0;

    for(auto hat : hats[pos]) {
        if(mask & (1LL << (hat - 1))) {
            continue;
        }

        ways = (ways + findNumberOfWaysBrute(mask | (1LL << (hat - 1)), hats)) % MOD;
    }

    return ways;
}

int numberWaysHelper(int mask, int hat, vector<vector<int>>& dp, map<int, vector<int>>& hatPeopleMapping, int numPeople) {
    if(__builtin_popcount(mask) == numPeople) {
        return 1;
    }

    if(hat > 40) return 0;

    if(dp[mask][hat] != -1) {
        return dp[mask][hat];
    }

    int ways = numberWaysHelper(mask, hat + 1, dp, hatPeopleMapping, numPeople);

    for(int people : hatPeopleMapping[hat]) {
        if(mask & (1 << people)) continue;

        ways = (ways + numberWaysHelper(mask | (1 << people), hat + 1, dp, hatPeopleMapping, numPeople)) % MOD;
    }

    return dp[mask][hat] = ways;
}

int numberWays(vector<vector<int>>& hats) {
    map<int, vector<int>> hatPeopleMapping;

    for(int i = 0; i < hats.size(); i++) {
        for(int j = 0; j < hats[i].size(); j++) {
            hatPeopleMapping[hats[i][j]].push_back(i);
        }
    }

    vector<vector<int>> dp((1 << 10) - 1, vector<int>(41, -1));

    return numberWaysHelper(0, 1, dp, hatPeopleMapping, hats.size());
}

vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
    
}

int main() {
    vector<string> req_skills = {"java", "nodejs", "reactjs"};
    vector<vector<string>> people = {{"java"}, {"nodejs"}, {"nodejs", "reactjs"}};

    for(auto x : smallestSufficientTeam(req_skills, people)) {
        cout << x << ' ';
    }

    return 0;
}