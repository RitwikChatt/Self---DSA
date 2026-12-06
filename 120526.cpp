#include<bits/stdc++.h>
using namespace std;

long long smallestSufficientTeamHelper(int person, int skills, long long team, 
    map<string, int>& skillBITMapping, vector<vector<string>>& people) {
    
    if(skills == (1 << skillBITMapping.size()) - 1) return team;

    if(person >= people.size()) return -1LL;

    long long skip = smallestSufficientTeamHelper(person + 1, skills, team, skillBITMapping, people);

    for(auto skill : people[person]) {
        skills |= 1 << skillBITMapping[skill];
    }

    long long pick = smallestSufficientTeamHelper(person + 1, skills, team | (1LL << person), skillBITMapping, people);

    if(__builtin_popcountll(skip) < __builtin_popcountll(pick)) {
        return skip;
    }

    return pick;
}

vector<int> smallestSufficientTeam(vector<string>& req_skills, vector<vector<string>>& people) {
    map<string, int> skillBITMapping;

    for(int i = 0; i < req_skills.size(); i++) {
        skillBITMapping[req_skills[i]] = i;
    }

    long long result = smallestSufficientTeamHelper(0, 0, 0, skillBITMapping, people);

    vector<int> team;

    for(int i = 0; i < 64; i++) {
        if(result & (1LL << i)) {
            team.push_back(i);
        }
    }

    return team;
}

int main() {
    vector<string> req_skills = {"hdbxcuzyzhliwv","uvwlzkmzgis","sdi","bztg","ylopoifzkacuwp","dzsgleocfpl"};
    vector<vector<string>> people = {{"hdbxcuzyzhliwv","dzsgleocfpl"},{"hdbxcuzyzhliwv","sdi","ylopoifzkacuwp","dzsgleocfpl"},{"bztg","ylopoifzkacuwp"},{"bztg","dzsgleocfpl"},{"hdbxcuzyzhliwv","bztg"},{"dzsgleocfpl"},{"uvwlzkmzgis"},{"dzsgleocfpl"},{"hdbxcuzyzhliwv"},{},{"dzsgleocfpl"},{"hdbxcuzyzhliwv"},{},{"hdbxcuzyzhliwv","ylopoifzkacuwp"},{"sdi"},{"bztg","dzsgleocfpl"},{"hdbxcuzyzhliwv","uvwlzkmzgis","sdi","bztg","ylopoifzkacuwp"},{"hdbxcuzyzhliwv","sdi"},{"hdbxcuzyzhliwv","ylopoifzkacuwp"},{"sdi","bztg","ylopoifzkacuwp","dzsgleocfpl"},{"dzsgleocfpl"},{"sdi","ylopoifzkacuwp"},{"hdbxcuzyzhliwv","uvwlzkmzgis","sdi"},{},{},{"ylopoifzkacuwp"},{},{"sdi","bztg"},{"bztg","dzsgleocfpl"},{"sdi","bztg"}};

    for(auto it : smallestSufficientTeam(req_skills, people)) {
        cout << it << ' ';
    }
    return 0;
}