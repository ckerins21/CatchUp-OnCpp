#include <utility>
#include <vector>
#include <iostream>
using namespace std;

int findCrossing(vector<pair<double, double>>& positions, double line_y) {
	for (int i = 1; i < positions.size(); i++) {
		double prev_y = positions[i - 1].second;
		double curr_y = positions[i].second;

		if ((prev_y - line_y) * (curr_y - line_y) < 0) {
			return i;
		}
	}
	return -1;
}

int main() {
	vector<pair<double, double>> pos = { {10,5},{10,3},{10,1},{10,-1},{10,-3} };
	cout << findCrossing(pos, 0.0) << endl;  // 3
	return 0;
}