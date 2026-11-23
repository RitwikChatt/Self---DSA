#include<bits/stdc++.h>
using namespace std;

int kInversePairs(int n, int k) {
    if(k > n * (n - 1) / 2) return 0;

    const int MOD = 1e9 + 7;

    vector<int> prev(k + 1);

    prev[0] = 1;

    for(int i = 1; i <= n; i++) {
        vector<int> curr(k + 1);
        curr[0] = 1;

        for(int j = 1; j <= k; j++) {
            curr[j] = (prev[j] + curr[j - 1]) % MOD;

            if(j - i >= 0) {
                curr[j] = ((curr[j] - prev[j - i]) % MOD + MOD) % MOD;
            }
        }

        prev = curr;
    }

    return prev[k];
}

int numTrees(int n) {
    // dp[i] -> Number of structurally unique BSTs which has exactly i nodes

    vector<int> dp(n + 1);

    dp[0] = 1;

    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= i; j++) {
            dp[i] += dp[j - 1] * dp[i - j];
        }
    }

    return dp[n];
}

class TreeNode {
    public:
    int val;
    TreeNode *left, *right;

    TreeNode(int val) {
        this->val = val;
        this->left = NULL;
        this->right = NULL;
    }
};

void levelOrderTraversal(TreeNode* root) {
    queue<TreeNode*> q;
    q.push(root);

    while(!q.empty()) {
        int sz = q.size();

        for(int i = 0; i < sz; i++) {
            auto node = q.front();
            q.pop();

            cout << node->val << ' ';

            if(node->left) {
                q.push(node->left);
            }

            if(node->right) {
                q.push(node->right);
            }
        }

        cout << endl;
    }
}

vector<TreeNode*> build(int start, int end, 
    vector<vector<vector<TreeNode*>>>& cache) {
    if(start > end) {
        return vector<TreeNode*>{NULL};
    }

    if(!cache[start][end].empty()) {
        return cache[start][end];
    }

    vector<TreeNode*> result;

    for(int val = start; val <= end; val++) {
        vector<TreeNode*> lefts = build(start, val - 1, cache), 
            rights = build(val + 1, end, cache);

        for(auto lst : lefts) {
            for(auto rst : rights) {
                TreeNode* root = new TreeNode(val);
                
                root->left = lst;
                root->right = rst;

                result.push_back(root);
            }
        }
    }

    return cache[start][end] = result;
}

vector<TreeNode*> generateTrees(int n) {
    vector<vector<vector<TreeNode*>>> cache(n + 1, 
        vector<vector<TreeNode*>>(n + 1));
    return build(1, n, cache);
}

bool canWin(int maxChoosableInteger, int desiredTotal, int mask, vector<int>& dp) {
    if(dp[mask] != -1) {
        return dp[mask];
    }

    int sum = 0;

    for(int i = 1; i <= maxChoosableInteger; i++) {
        if(mask & (1 << i)) {
            sum += i;
        }
    }

    for(int i = 1; i <= maxChoosableInteger; i++) {
        if(mask & (1 << i)) continue;

        if(sum + i >= desiredTotal or !canWin(maxChoosableInteger, desiredTotal, mask | (1 << i), dp)) {
            return dp[mask] = true; 
        }
    }

    return dp[mask] = false;
}

bool canIWin(int maxChoosableInteger, int desiredTotal) {
    if(desiredTotal <= 0) {
        return true;
    }

    if(maxChoosableInteger * (maxChoosableInteger + 1) / 2 < desiredTotal) {
        return false;
    }

    vector<int> dp(1 << (maxChoosableInteger + 1), -1);

    return canWin(maxChoosableInteger, desiredTotal, 0, dp);
}

int main() {
    int maxChoosableInteger = 10, desiredTotal = 11;

    canIWin(maxChoosableInteger, desiredTotal) ? cout << "true" : cout << "false";
    return 0;
}