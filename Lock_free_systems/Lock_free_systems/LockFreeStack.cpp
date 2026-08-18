#include <iostream>
#include <atomic>

struct Node {
	int data;
	Node* next;
	Node(int val) : data(val), next(nullptr) {}

};

class NaiveLockFreeStack {
private:
	std::atomic<Node*> head_{ nullptr };

public:
	void push(int val) {
		Node* new_node = new Node(val);

		//Need to create a CAS loop to make head_ point to new_node

		Node* expected = head_.load(std::memory_order_relaxed);
		do {
			new_node->next = expected; //Always pointing to the latest head
		}
		while(!head_.compare_exchange_weak(
			expected, new_node,
			std::memory_order_release,
			std::memory_order_relaxed)) {
			// expected was reloaded by failed CAS, retry
		}
	
	bool pop(int& result) {
		
		return false;
	
	}


