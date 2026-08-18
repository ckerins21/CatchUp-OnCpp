// Given a vector of integers and a target, return the indices
// of the two numbers that add up to the target.
// Use an unordered_map for O(1) lookup.
//
// Example:
// nums = {2, 7, 11, 15}, target = 9
// Output: {0, 1}  (because 2 + 7 = 9)

#include <vector>
#include <iostream>
#include <unordered_map>
using namespace std;

vector<int> twoSum(vector<int>& nums, int target) {
    std::unordered_map<int, int> seen;
    int complement;
    for (int i = 0; i < nums.size(); i++) {

        complement = target - nums[i];

        auto it = seen.find(complement);
        if (it != seen.end()) {
            return { it->second, i };
        }

        seen[nums[i]] = i;
    } 

    return {};
}

int main() {
    vector<int> nums = { 2, 7, 11, 15 };
    auto result = twoSum(nums, 26);
    cout << result[0] << ", " << result[1] << endl;  // should print 0, 1
    return 0;
}
    return 0;
}