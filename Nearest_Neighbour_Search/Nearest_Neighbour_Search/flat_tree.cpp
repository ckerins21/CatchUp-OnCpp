#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <iostream>

struct point {
	std::vector<double> coords;
	int id; 
};

struct KDNode {
	point point_;
	int left_idx = -1;
	int right_idx = -1; 
	int axis = 0;
};

class KDTree {
private:
	std::vector<KDNode> nodes;
	int root_idx = -1;
	int k_dims;

	int buildRecursive(std::vector<point>& points, int start, int end, int depth) {
		if (start >= end) return -1;

		int axis = depth % k_dims;
		int mid = start + (end - start) / 2;

		//O(N) median finding

		std::nth_element(points.begin() + start,
			points.begin() + mid,
			points.begin() + end,
			[axis](const point& a, const point& b) {
				return a.coords[axis] < b.coords[axis];
			});

		KDNode node;
		node.point_ = points[mid];
		node.axis = axis;

		int current_idx = nodes.size();
		nodes.push_back(node); //store value in contiguous memory 

		//Recursively build children
		nodes[current_idx].left_idx = buildRecursive(points, start, mid, depth + 1);
		nodes[current_idx].right_idx = buildRecursive(points, mid + 1, end, depth + 1);

		return current_idx;

	}

	//This is thee private part for the neartest neighbour search (O(log N)))

	double distance(const point& a, const point& b) {
		double dist = 0;
		for (int i = 0; i < k_dims; ++i) {
			double d = a.coords[i] - b.coords[i];
			dist += d * d;
		}

		return dist;
	}

	void searchNearest(int node_idx, const point& target, point& best_point, double& best_dist) {
		if (node_idx == -1) return;

		KDNode& current = nodes[node_idx];
		double d = distance(current.point_, target);

		if (d < best_dist) {
			best_dist = d;
			best_point = current.point_;
		}

		int axis = current.axis;
		double axis_dist = target.coords[axis] - current.point_.coords[axis];

		//Determine which path to traverse first

		int first_path = (axis_dist < 0) ? current.left_idx : current.right_idx;
		int second_path = (axis_dist < 0) ? current.right_idx : current.left_idx;

		//pruning: only check the second path if the hypersphere crosses the splitting plane
		searchNearest(first_path, target, best_point, best_dist);

		if (axis_dist * axis_dist < best_dist) {
			searchNearest(second_path, target, best_point, best_dist);
		}
	}

public:
	KDTree(std::vector<point>& points) {
		if (points.empty()) return;
		k_dims = points[0].coords.size();
		nodes.reserve(points.size()); //pre-allocate to prevent allocation
		root_idx = buildRecursive(points, 0, points.size(), 0);
	}

	//This is the public class for nearest neighbour search

	point getNearest(const point& target) {
		point best_point;
		double best_dist = std::numeric_limits<double>::max();
		searchNearest(root_idx, target, best_point, best_dist);
		return best_point;
	}
};

int main() {

	std::vector<point> tracked_objects = {
			{{2.0, 3.0, 1.0}, 101},
			{{5.0, 4.0, 2.0}, 102},
			{{9.0, 6.0, 0.5}, 103},
			{{4.0, 7.0, 3.0}, 104},
			{{8.0, 1.0, 1.5}, 105},
			{{7.0, 2.0, 2.5}, 106}
	};

	KDTree tree(tracked_objects);

	point target = { {9.0, 2.0, 1.0}, 0 };

	point nearest = tree.getNearest(target);

	std::cout << "Target point : (" << target.coords[0] << ", "
		<< target.coords[1] << ", " << target.coords[2] << ")\n";

	std::cout << "Nearest Object ID: " << nearest.id << "\n";
	std::cout << "Nearest Coordinates: (" << nearest.coords[0] << ", "
		<< nearest.coords[1] << ", " << nearest.coords[2] << ")\n";

	return 0;
}