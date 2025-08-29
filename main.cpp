#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>
using namespace std;

vector<vector<pair<int, int>>> twoSumMultipleTargets(vector<int>& nums, vector<int>& targets) {
    vector<vector<pair<int, int>>> results;

    for (int target : targets) {
        unordered_map<int, int> mp; // value -> index
        set<pair<int, int>> uniquePairs; // avoid duplicates
        vector<pair<int, int>> currentTargetPairs;

        for (int i = 0; i < nums.size(); i++) {
            int complement = target - nums[i];

            if (mp.find(complement) != mp.end()) {
                int j = mp[complement];
                // Ensure smallest index first for uniqueness
                pair<int, int> pairResult = {min(i, j), max(i, j)};
                if (uniquePairs.find(pairResult) == uniquePairs.end()) {
                    uniquePairs.insert(pairResult);
                    currentTargetPairs.push_back(pairResult);
                }
            }
            mp[nums[i]] = i;
        }

        results.push_back(currentTargetPairs);
    }

    return results;
}

int main() {
    vector<int> nums = {2, 7, 11, 15, 6, 4, -1, 8};
    vector<int> targets = {7};

    auto results = twoSumMultipleTargets(nums, targets);

    for (int t = 0; t < targets.size(); t++) {
        cout << "Target " << targets[t] << ": ";
        if (results[t].empty()) {
            cout << "No pairs found";
        } else {
            for (auto& p : results[t]) {
                cout << "[" << p.first << "," << p.second << "] ";
            }
        }
        cout << endl;
    }

    return 0;
}
