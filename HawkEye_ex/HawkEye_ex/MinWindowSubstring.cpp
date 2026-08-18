#include <vector>
#include <string>
#include <iostream>

using namespace std;

string minWindow(const string& s, const string& t) {


	int s_len = s.length();
	int required = t.length();

	if (s.empty() || t.empty() || s_len < required) {
		return "";
	}

	int seen[128] = {};
	for (char c : t) {
		seen[c]++;
	}

	int min_len = INT_MAX;
	int min_left = 0;
	int left = 0;

	for (int right = 0; right < s_len; right++) {
		if (seen[s[right]] > 0) {
			required--;
		}

		seen[s[right]]--;
		while (required == 0) {
			if (right - left + 1 < min_len) {
				min_len = right - left + 1;
				min_left = left;
			}

			seen[s[left]]++;

			if (seen[s[left]] > 0) {
				required++;
			}
			left++;
	}
	
	

	}

	return min_len == INT_MAX ? "" : s.substr(min_left, min_len);
	

}

void runTest(int testNum, const string& s, const string& t, const string& expected) {
	string result = minWindow(s, t);

	cout << "Test " << testNum << ":\n";
	cout << "  Input String (s):    \"" << s << "\"\n";
	cout << "  Target Characters(t): \"" << t << "\"\n";
	cout << "  Expected Output:      \"" << expected << "\"\n";
	cout << "  Actual Result:        \"" << result << "\"\n";

	if (result == expected) {
		cout << "  Status:               [PASS]\n";
	}
	else {
		cout << "  Status:               [FAIL]\n";
	}
	cout << "--------------------------------------------------\n";
}

int main() {
	cout << "==================================================\n";
	cout << "        RUNNING MINIMUM WINDOW SUBSTRING TESTS     \n";
	cout << "==================================================\n\n";

	// Case 1: The standard LeetCode textbook example
	runTest(1, "ADOBECODEBANC", "ABC", "BANC");

	// Case 2: Entire string matches target exactly
	runTest(2, "a", "a", "a");

	// Case 3: Target needs duplicate letters (Two 'A's)
	runTest(3, "AAAFBANCABAA", "AA", "AA");

	// Case 4: Target contains letters that don't exist in s (Should return empty string)
	runTest(4, "ABCD", "XYZ", "");

	// Case 5: Target string is longer than the source string (Impossible match)
	runTest(5, "A", "AA", "");

	// Case 6: Target characters are scattered, multiple potential windows
	runTest(6, "COFFEETOASTDONUT", "OOD", "DONUT");

	return 0;
}