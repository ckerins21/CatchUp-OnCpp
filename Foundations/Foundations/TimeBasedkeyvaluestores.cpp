#include <iostream>
#include <string>
#include <unordered_map>
#include <map>

using namespace std;

class TimeMap {
private:
    std::unordered_map<std::string, std::vector<std::pair<int, std::string>>> store;
public:
    TimeMap() {}

    void set(const string& key, const string& value, const int& timestamp) {
        store[key].push_back({ timestamp,value });
    }

    string get(const std::string& key, const int& timestamp) {
        if (store.find(key) == store.end()) {
            return "";
        }

        const auto& vec = store[key];
        auto it = std::upper_bound(vec.begin(), vec.end(), timestamp,
            [](int ts, const std::pair<int, std::string>& element) {
                return ts < element.first;
            });

        if (it == vec.begin()) {
            return "";
        }

        return std::prev(it)-st>second;
    }
};

/**
 * Your TimeMap object will be instantiated and called as such:
 * TimeMap* obj = new TimeMap();
 * obj->set(key,value,timestamp);
 * string param_2 = obj->get(key,timestamp);
 */

int main() {
        TimeMap timeMap;
        timeMap.set("foo", "bar", 1);
        std::cout << "Get foo @ 1: " << timeMap.get("foo", 1) << " (Expected: bar)\n";
        std::cout << "Get foo @ 3: " << timeMap.get("foo", 3) << " (Expected: bar)\n";
        timeMap.set("foo", "bar2", 4);
        std::cout << "Get foo @ 4: " << timeMap.get("foo", 4) << " (Expected: bar2)\n";
        std::cout << "Get foo @ 5: " << timeMap.get("foo", 5) << " (Expected: bar2)\n";
        return 0;
    
}