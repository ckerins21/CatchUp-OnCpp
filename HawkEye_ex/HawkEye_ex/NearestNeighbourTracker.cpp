#include <vector>
#include <iostream>

using namespace std;

struct Point {
	double x, y;
};

double distance(Point a, Point b) {
	double dx = a.x - b.x;
	double dy = a.y - b.y;
	return sqrt(dx * dx + dy * dy);
}

struct Track {
	int id;
	vector<Point> history;
};

class Tracker {

	vector<Track> tracks;
	int next_id = 0;
	double max_dist;

public:
	Tracker(double max_d) : max_dist(max_d) {}

	void update(vector<Point>& detections) {
		vector<bool> matched(detections.size(), false);

		for (auto& track : tracks) {
			Point last = track.history.back();
			double best_dist = max_dist;
			int best_idx = -1;

			for (int i = 0; i < detections.size(); i++) {
				if (matched[i]) continue;
				double d = distance(last, detections[i]);
				if (d < best_dist) {
					best_dist = d;
					best_idx = i;
				}
			}

			if (best_idx >= 0) {
				track.history.push_back(detections[best_idx]);
				matched[best_idx] = true;
			}
		}

		for (int i = 0; i < detections.size(); i++) {
			if (!matched[i]) {
				Track t;
				t.id = next_id++;
				t.history.push_back(detections[i]);
				tracks.push_back(t);
			}
		}
	}
};


int main() {
	Tracker tracker(50.0);

	vector<Point> f0 = { {100,200}, {300,400} };
	tracker.update(f0);

	vector<Point> f1 = { {105,205}, {295,410} };
	tracker.update(f1);

	vector<Point> f2 = { {110,210}, {290,420}, {500,500} };
	tracker.update(f2);

	tracker.print();
	// Track 0: (100,200) (105,205) (110,210)
	// Track 1: (300,400) (295,410) (290,420)
	// Track 2: (500,500)
	return 0;
}
