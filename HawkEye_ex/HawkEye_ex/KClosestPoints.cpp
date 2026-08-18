// Given a vector of 2D points, find the K closest to the origin (0,0).
// Use a priority queue (max heap).
// Distance = x*x + y*y (no need for sqrt, just compare squared distances)
//
// Example:
// points = {{3,3}, {5,-1}, {-2,4}}, k = 2
// Output: {{3,3}, {-2,4}}  (distances: 18, 26, 20, so closest two are 18 and 20)

#include <vector>
#include <queue>
#include <iostream>
#include <chrono>
using namespace std;

vector<vector<int>> kClosest(const vector<vector<int>>& points, int k) {

	priority_queue<pair<int, vector<int>>> maxHeap;
	for (int i = 0; i < points.size(); i++) {
		int dist = points[i][0] * points[i][0] + points[i][1] * points[i][1];
		maxHeap.push({ dist, points[i] });
		if (maxHeap.size() > k) maxHeap.pop();
	}
	vector<vector<int>> result;
	while (!maxHeap.empty()) {
		result.push_back(maxHeap.top().second);
		maxHeap.pop();
	}
	return result;
}

int main() {
	// Small test case
	vector<vector<int>> points = { {3,3}, {5,-1}, {-2,4} };

	cout << "=== Baseline Performance Test ===" << endl;
	cout << "Small dataset (3 points, k=2):" << endl;

	auto start = chrono::high_resolution_clock::now();
	auto result = kClosest(points, 2);
	auto end = chrono::high_resolution_clock::now();

	auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
	cout << "Time: " << duration.count() << " microseconds" << endl;
	cout << "Result: ";
	for (auto& p : result) {
		cout << "[" << p[0] << "," << p[1] << "] ";
	}
	cout << endl << endl;

	// Large test case
	cout << "Large dataset (10,000 points, k=100):" << endl;
	vector<vector<int>> largePoints;
	for (int i = 0; i < 10000; ++i) {
		largePoints.push_back({ i, i + 1 });
	}

	start = chrono::high_resolution_clock::now();
	result = kClosest(largePoints, 100);
	end = chrono::high_resolution_clock::now();

	duration = chrono::duration_cast<chrono::microseconds>(end - start);
	cout << "Time: " << duration.count() << " microseconds" << endl;
	cout << "Result size: " << result.size() << endl;

	return 0;
}
