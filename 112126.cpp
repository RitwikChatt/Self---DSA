#include<bits/stdc++.h>
using namespace std;

void generateAllPermutations(int idx, vector<int>& permutation, 
    int visited, int n, int k, int mod, int& ans) {

    if(idx == n) {
        int inversePairs = 0;

        for(int i = 0; i < n - 1; i++) {
            for(int j = i + 1; j < n; j++) {
                if(permutation[i] > permutation[j]) {
                    inversePairs++;
                }

                if(inversePairs > k) {
                    return;
                }
            }
        }

        if(inversePairs == k) {
            ans = (ans + 1) % mod;
        }

        return;
    }

    for(int i = 1; i <= n; i++) {
        if(visited & (1 << i)) continue;

        permutation.push_back(i);

        generateAllPermutations(idx + 1, permutation, 
            visited | (1 << i), n, k, mod, ans);

        permutation.pop_back();
    }
}

int kInversePairsBrute(int n, int k) {
    if(k > n * (n - 1) / 2) {
        return 0;
    }
    
    vector<int> permutation;

    int visited = 0, mod = 1e9 + 7, ans = 0;

    generateAllPermutations(0, permutation, visited, n, k, mod, ans);

    return ans;
}

int main() {
    
    return 0;
}