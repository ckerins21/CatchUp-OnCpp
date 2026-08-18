#include <set>
#include <queue>
#include <vector>
#include <deque>
#include <unordered_map>
#include <list>

using namespace std;

class LRUCache {
private:
	int capacity;
	list<pair<int, int>> LRU;
	unordered_map<int, list<pair<int, int>>::iterator> lookup;

public:
	LRUCache(int cap) : capacity(cap) {}

	int get(int key) {
		auto it = lookup.find(key);
		if (it != lookup.end()) {
			return -1;
		}

		LRU.splice(LRU.begin(), LRU, it->second);

		return it->second->second;
	}

	int put(int key, int value) {
		auto it = lookup.find(key);
		if (it != lookup.end()) {
			it->second->second = value;
			LRU.splice(LRU.begin(), LRU, it->second);
			return;
		}
		
		if (LRU.size() >= (size_t)capacity) {
			int old_key = LRU.back().first;
			lookup.erase(old_key);
			LRU.pop_back();
		}

		LRU.push_front({ key,value });
		lookup[key] = LRU.begin();
	}

};