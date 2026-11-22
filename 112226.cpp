#include<bits/stdc++.h>
using namespace std;

int kInversePairs2DDP(int n, int k) {
    // dp[i][j] -> Number of permutations of i numbers with j inverse pairs

    const int MOD = 1e9 + 7;

    vector<vector<int>> dp(n + 1, vector<int>(k + 1));

    dp[0][0] = 1;

    for(int i = 1; i <= n; i++) dp[i][0] = 1;

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= k; j++) {
            for(int newPairs = 0; newPairs <= min(i - 1, j); newPairs++) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j - newPairs]) % MOD;
            }
        }
    }

    return dp[n][k];
}

int kInversePairs1DDP(int n, int k) {
    const int MOD = 1e9 + 7;

    vector<int> prev(k + 1);

    prev[0] = 1;

    for(int i = 1; i <= n; i++) {
        vector<int> curr(k + 1);
        curr[0] = 1;

        for(int j = 1; j <= k; j++) {
            for(int newPairs = 0; newPairs <= min(i - 1, j); newPairs++) {
                curr[j] = (curr[j] + prev[j - newPairs]) % MOD;
            }
        }

        prev = curr;
    }

    return prev[k];
}

int kInversePairsoOptimized2DDP(int n, int k) {
    // dp[i][j] -> Number of permutations of i numbers with j inverse pairs

    const int MOD = 1e9 + 7;

    vector<vector<int>> dp(n + 1, vector<int>(k + 1));

    dp[0][0] = 1;

    for(int i = 1; i <= n; i++) dp[i][0] = 1;

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= k; j++) {
            dp[i][j] = (dp[i - 1][j] + dp[i][j - 1]) % MOD;
            
            if(j - i >= 0) {
                dp[i][j] = (dp[i][j] - dp[i - 1][j - i]) % MOD;
            }

            dp[i][j] = (dp[i][j] % MOD + MOD) % MOD; 
        }
    }

    return dp[n][k];
}

int kInversePairsoOptimized1DDP(int n, int k) {
    const int MOD = 1e9 + 7;

    vector<int> prev(k + 1);

    prev[0] = 1;

    for(int i = 1; i <= n; i++) {
        vector<int> curr(k + 1);
        curr[0] = 1;

        for(int j = 1; j <= k; j++) {
            curr[j] = (prev[j] + curr[j - 1]) % MOD;
            
            if(j - i >= 0) {
                curr[j] = (curr[j] - prev[j - i]) % MOD;
            }

            curr[j] = (curr[j] % MOD + MOD) % MOD; 
        }

        prev = curr;
    }

    return prev[k];
}

int main() {
    int n = 3, k = 1;

    cout << kInversePairsoOptimized1DDP(n, k) << endl;
    return 0;
}