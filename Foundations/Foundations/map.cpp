
/*This file is to refresh the implementations of core functions

1. std::map<int, int> — insert, erase by key, erase by iterator, 
find, lower_bound, upper_bound, iterate forward and backward

2. std::unordered_map<int, int> — insert, erase, find, count,
iterate(order not guaranteed)

3. std::set<int> — same operations as map but keys only

4. std::multimap<int, int> — allowing duplicate keys, equal_range

5. std::priority_queue — max heap default, min heap via greater<>

6. std::deque<int> — push_front, push_back, pop_front, pop_back

7. std::list<int> — iterators stay valid after splice, doubly linked*/

#include <map>
#include <iostream>
#include <string>
#include <unordered_map>
#include <set>
#include <queue>
#include <vector>
#include <deque>
#include <list>

using namespace std;

// PASSED BY CONST REFERENCE TO PREVENT COPYING
void implementing_map(const std::map<int, string>& m, int fruit_no, int lb, int ub) {

	// 1. Finding
	auto it = m.find(fruit_no);
	if (it != m.end()) {
		cout << "Using m.find(x). We found that fruit number " << fruit_no << " is " << it->second << endl;
	}
	else {
		std::cout << "Fruit number " << fruit_no << " Not found." << endl;
	}

	// 2. Finding lower bound and stepping forward/backward
	it = m.lower_bound(lb);
	if (it != m.end()) {
		cout << "Using m.lower_bound(x). We found that lower bound " << lb << " is " << it->first << endl;

		// Check forward element independently
		auto next_it = std::next(it);
		if (next_it != m.end()) {
			std::cout << "Next element: " << next_it->first << "\n";
		}
		else {
			std::cout << "There is no element next" << endl;
		}

		// Check backward element independently
		if (it != m.begin()) {
			auto prev_it = std::prev(it);
			std::cout << "Previous element: " << prev_it->first << "\n";
		}
		else {
			std::cout << "There is no element before this" << endl;
		}
	}
	else {
		std::cout << "No element is greater than or equal " << lb << std::endl;
	}

	// 3. Finding upperbound (FIXED: now passing 'ub')
	it = m.upper_bound(ub);
	if (it != m.end()) {
		cout << "Using m.upper_bound(x). We found that upper bound " << ub << " is " << it->first << endl;
	}
	else {
		std::cout << "No element is strictly greater than " << ub << std::endl;
	}
}

void implementing_unordered_map() {

	std::unordered_map<int, std::string> umap_x;

	//insertion

	umap_x[10] = "Laptop";						//Operator method
	umap_x.insert({ 20, "Smart Phone" });		//Initalizer list pair
	umap_x.insert(std::make_pair(30, "Tablet"));//Explicit pair creation
	umap_x.emplace(40, "Smartwatch");			//in place construction (efficient)

	cout << "-----Initial Map state --------" << endl;

	for (const auto& pair : umap_x) {
		cout << "Key: " << pair.first << " -> Value:" << pair.second << endl;
	}
	cout << endl;

	//3.Finding elements
	int search_key = 20;
	auto it = umap_x.find(search_key);
	if (it != umap_x.end()) {
		cout << "Found element! key " << search_key << "Maps on to " << it->second << endl;
	}
	else {
		cout << "Key " << search_key << "Not found"; 
	}

	// 4. COUNTING ELEMENTS 
	// Returns either 0 or 1 because keys are unique. Useful for checking existence.
	int check_key = 50;
	if (umap_x.count(check_key)) {
		cout << "Key " << check_key << " exists in the map." << endl;
	}
	else {
		cout << "Key " << check_key << " does not exist." << endl;
	}
	cout << endl;

	// 5. ERASING / DELETING ELEMENTS
	cout << "--- Erasing Elements ---" << endl;

	// Erase by key directly
	umap_x.erase(30);
	cout << "Erased key 30 directly." << endl;

	//erase by iterator safely

	auto erase_it = umap_x.find(40);
	if (erase_it != umap_x.end()) {
		umap_x.erase(erase_it);
		cout << "Erased key 40 via iterator search" << endl;
	}

	cout << endl;

	cout << "--Final Map state---" << endl;
	for (const auto& [key, value] : umap_x) {
		cout << "Key: " << key << "-> VALUE: " << value << endl;
	}


}

void implementing_set() {
	std::set<int> s;

	s.insert(40);
	s.insert(10);
	s.insert(20);
	s.insert(30);
	s.insert(50);
	s.insert(70);
	s.insert(90);
	s.insert(100);

	for (auto it = s.begin(); it != s.end(); ++it) {
		cout << *it << " "; //set iterators dereference directly to the value
	}

	cout << "\n\n";

	// 3. BACKWARD ITERATION
	cout << "--- Backward Iteration ---" << endl;

	if (!s.empty()) {
		auto it = s.end();
		while (it != s.begin()) {
			--it;
			cout << *it << " ";
		}
	}

	cout << "\n\n";
	// 4. FINDING AN ELEMENT
	int search_val = 30;
	auto find_it = s.find(search_val);
	if (find_it != s.end()) {
		cout << "Found element: " << *find_it << endl;
	}
	else {
		cout << search_val << " not found in set." << endl;
	}

	// 5. LOWER BOUND (First element >= value)
	auto lb_it = s.lower_bound(25); // Should point to 30
	if (lb_it != s.end()) {
		cout << "Lower bound for 25 is: " << *lb_it << endl;
	}

	// 6. UPPER BOUND (First element > value)
	auto ub_it = s.upper_bound(30); // Should point to 40
	if (ub_it != s.end()) {
		cout << "Upper bound for 30 is: " << *ub_it << endl;
	}
	cout << endl;

	// 7. ERASING / DELETING ELEMENTS
	cout << "--- Erasing Elements ---" << endl;

	// Erase by key directly
	s.erase(10);
	cout << "Erased value 10 directly." << endl;

	// Erase by iterator safely
	auto erase_it = s.find(30);
	if (erase_it != s.end()) {
		s.erase(erase_it); // Removes 30 from the set
		cout << "Erased value 30 via iterator." << endl;
	}
	cout << endl;

	// Final Verification
	cout << "--- Final Set State ---" << endl;
	for (int val : s) { // Range-based loop for scannability
		cout << val << " ";
	}
	cout << endl; // Output: 20 40
}


void implementing_priority_queue() {
	// MAX HEAP (Default behavior: largest element stays at the top)
	std::priority_queue<int> max_heap;
	max_heap.push(10);
	max_heap.push(30);
	max_heap.push(20);

	std::cout << "Max Heap top: " << max_heap.top() << "\n"; // Output: 30
	max_heap.pop(); // Removes 30

	// MIN HEAP (Using greater<> structure: smallest element stays at the top)
	std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
	min_heap.push(10);
	min_heap.push(30);
	min_heap.push(20);

	std::cout << "Min Heap top: " << min_heap.top() << "\n"; // Output: 10
	min_heap.pop(); // Removes 10
}

void implementing_deque() {
	std::deque<int> dq;

	// 1. PUSHING DATA TO BOTH ENDS
	dq.push_back(20);   // State: [20]
	dq.push_back(30);   // State: [20, 30]
	dq.push_front(10);  // State: [10, 20, 30]

	std::cout << "Front element: " << dq.front() << ", Back element: " << dq.back() << "\n";

	// 2. POPPING DATA FROM BOTH ENDS
	dq.pop_front();     // State: [20, 30]
	dq.pop_back();      // State: [20]

	std::cout << "Final remaining element: " << dq.front() << "\n"; // Output: 20
}

void implementing_list() {
	std::list<int> listA = { 1, 2, 3 };
	std::list<int> listB = { 10, 20, 30 };

	// Grab an iterator pointing to item '20' in listB
	auto it_to_twenty = ++listB.begin();
	std::cout << "Target element before splice: " << *it_to_twenty << "\n";

	// SPLICE: Transfer an element from listB into listA without reallocating nodes
	// Moves element '20' from listB right to the beginning of listA
	listA.splice(listA.begin(), listB, it_to_twenty);

	// ITERATOR VALIDITY PROOF
	// The node didn't move in memory, so our pointer to it is perfectly safe!
	std::cout << "Target element after splice: " << *it_to_twenty << "\n";

	// Print verify lists
	std::cout << "ListA state: ";
	for (int x : listA) std::cout << x << " "; // Output: 20 1 2 3
	std::cout << "\n";
}

int main() {
	std::map<int, string> map_x = {
		{1, "Apple"},
		{2, "Banana"},
		{3, "Pear" },
		{4, "Strawberry"},
		{5, "Grape"}
	};

	implementing_map(map_x, 2, 2, 4);

	implementing_unordered_map();

	implementing_set();

	implementing_priority_queue();

	implementing_list();

	implementing_deque();

	
	return 0;
}
