#include<bits/stdc++.h>
using namespace std;

int smallestSufficientTeamHelper(int person, int skills, map<int, int>& personSkillSetMapping, 
    vector<vector<string>>& people, int totalSkills, vector<vector<int>>& dp) {
    
    if(skills == (1 << totalSkills) - 1) return 0;

    if(person >= people.size()) return INT_MAX;

    if(dp[person][skills] != -1) {
        return dp[person][skills];
    }

    int skip = smallestSufficientTeamHelper(person + 1, skills, personSkillSetMapping, people, totalSkills, dp);

    int pick = smallestSufficientTeamHelper(person + 1, skills | personSkillSetMapping[person], personSkillSetMapping, 
        people, totalSkills, dp);

    if(pick != INT_MAX) pick++;

    if(skip == INT_MAX) {
        return dp[person][skills] = pick;
    }

    if(pick == INT_MAX) {
        return dp[person][skills] = skip;
    }

    return dp[person][skills] = min(pick, skip);
}

vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
    map<string, int> skillBITMapping;

    for(int i = 0; i < req_skills.size(); i++) {
        skillBITMapping[req_skills[i]] = i;
    }

    map<int, int> personSkillSetMapping;

    for(int person = 0; person < people.size(); person++) {
        int mask = 0;

        for(auto skill : people[person]) {
            mask |= 1 << skillBITMapping[skill];
        }

        personSkillSetMapping[person] = mask;
    }

    vector<vector<int>> dp(people.size(), vector<int>(1 << req_skills.size()));

    for(int skillMask = 0; skillMask < 1 << req_skills.size(); skillMask++) {
        if(skillMask == (1 << req_skills.size()) - 1) {
            dp[people.size() - 1][skillMask] = 0;
        } else if((skillMask | personSkillSetMapping[people.size() - 1]) == (1 << req_skills.size()) - 1) {
            dp[people.size() - 1][skillMask] = 1;
        } else {
            dp[people.size() - 1][skillMask] = INT_MAX;
        }
    }

    for(int person = people.size() - 2; person >= 0; person--) {
        for(int skillMask = 0; skillMask < (1 << req_skills.size()); skillMask++) {
            int skip = dp[person + 1][skillMask], pick = INT_MAX;

            if(dp[person + 1][skillMask | personSkillSetMapping[person]] != INT_MAX) {
                pick = 1 + dp[person + 1][skillMask | personSkillSetMapping[person]];
            }

            dp[person][skillMask] = min(skip, pick);
        }
    }

    vector<int> team;

    int skills = 0, person = 0;

    while(skills != (1 << req_skills.size()) - 1) {
        int pick = dp[person][skills], skip = INT_MAX;

        if(person + 1 < people.size()) {
            skip = dp[person + 1][skills];
        }

        if(pick < skip) {
            team.push_back(person);
            skills |= personSkillSetMapping[person];
        }

        person++;
    }

    return team;
}

const int MOD = 1e9 + 7;

int numWaysHelper(int i, int j, int targetLength, string target, int wordLength, 
    map<char, vector<pair<int, int>>>& characterVSIndexAndFrequencyMapping, vector<vector<int>>& dp) {
    
    if(i == targetLength) return 1;

    if(j >= wordLength) return 0;

    if(dp[i][j] != -1) return dp[i][j];

    int ways = 0;

    for(auto& [index, freq] : characterVSIndexAndFrequencyMapping[target[i]]) {
        if(index < j) continue;

        ways = (ways + 1LL * freq * numWaysHelper(i + 1, index + 1, targetLength, target, wordLength, 
            characterVSIndexAndFrequencyMapping, dp) % MOD) % MOD;
    }

    return dp[i][j] = ways;
}

int numWays(vector<string>& words, string target) {
    vector<vector<int>> freq(26, vector<int>(words[0].length()));

    for(auto word : words) {
        for(int i = 0; i < word.length(); i++) {
            freq[word[i] - 'a'][i]++;
        }
    }

    vector<vector<int>> dp(target.length() + 1, vector<int>(words[0].length() + 1));

    for(int j = 0; j <= words[0].length(); j++) {
        dp[target.length()][j] = 1;
    }

    for(int i = target.length() - 1; i >= 0; i--) {
        for(int j = words[0].length() - 1; j >= 0; j--) {
            dp[i][j] = (dp[i][j + 1] + 1LL * freq[target[i] - 'a'][j] * dp[i + 1][j + 1] % MOD) % MOD;
        }
    }

    return dp[0][0];
}

int numWaysOptimal(vector<string>& words, string target) {
    vector<vector<int>> freq(26, vector<int>(words[0].length()));

    for(auto word : words) {
        for(int i = 0; i < word.length(); i++) {
            freq[word[i] - 'a'][i]++;
        }
    }

    vector<int> next(words[0].length() + 1);

    for(int j = 0; j <= words[0].length(); j++) {
        next[j] = 1;
    }

    for(int i = target.length() - 1; i >= 0; i--) {
        vector<int> curr(words[0].length() + 1);

        for(int j = words[0].length() - 1; j >= 0; j--) {
            curr[j] = (curr[j + 1] + 1LL * freq[target[i] - 'a'][j] * next[j + 1] % MOD) % MOD;
        }

        next = curr;
    }

    return next[0];
}

int main() {
    vector<string> words = {"acca", "bbbb", "caca"};
    string target = "aba";

    cout << numWaysOptimal(words, target) << endl;
    return 0;
}