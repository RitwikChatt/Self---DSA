#include<bits/stdc++.h>
using namespace std;

int minimumIncompatibilityHelper(int chosen, vector<int>& nums, int k, vector<int>& dp, vector<int>& validSubsetMasks) {
    int n = nums.size();

    if(chosen == (1 << n) - 1) {
        return 0;
    }

    if(dp[chosen] != -1) {
        return dp[chosen];
    }

    int res = INT_MAX;

    for(int subsetMask : validSubsetMasks) {
        if(!(subsetMask & chosen)) {
            int distinctElements = 0, maxi = INT_MIN, mini = INT_MAX;

            for(int i = 0; i < n; i++) {
                if(subsetMask & (1 << i)) {
                    distinctElements |= (1 << nums[i]);
                    maxi = max(maxi, nums[i]);
                    mini = min(mini, nums[i]);
                }
            }

            if(__builtin_popcount(distinctElements) == n / k) {
                int rest = minimumIncompatibilityHelper(chosen | subsetMask, nums, k, dp, validSubsetMasks);

                if(rest != INT_MAX) {
                    res = min(res, maxi - mini + rest);
                }
            }
        }
    }

    return dp[chosen] = res;
}

int minimumIncompatibility(vector<int>& nums, int k) {
    int chosen = 0, n = nums.size();

    vector<int> dp(1 << n, -1), validSubsetMasks;

    for(int subsetMask = 0; subsetMask < (1 << n); subsetMask++) {
        if(__builtin_popcount(subsetMask) == n / k) {
            validSubsetMasks.push_back(subsetMask);
        }
    }

    int ans = minimumIncompatibilityHelper(chosen, nums, k, dp, validSubsetMasks);

    return ans == INT_MAX ? -1 : ans;
}

int maximumANDSum(vector<int>& nums, int numSlots) {
    
}

int main() {
    vector<int> nums = {1,3,10,4,7,1};
    int numSlots = 9;

    cout << maximumANDSum(nums, numSlots) << endl;
    return 0;
}