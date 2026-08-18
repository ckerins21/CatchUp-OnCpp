#include <list>
#include <unordered_map>
#include <string>
#include <set>
#include <stdexcept>
#include <cassert>
#include <iostream>

using namespace std;

struct Log {

	int LogId;
	long timestamp;
	int severity;
	std::string payload;
	
	bool operator<(const Log& other) const{
		if (timestamp != other.timestamp) {
			return timestamp < other.timestamp;
		}
		return LogId < other.LogId;
	}
};

class LogServer {
	static constexpr int MAX_LOGS = 100000;
	std::set<Log> timeRegistry;
	std::unordered_map<int, std::set<Log>::iterator> lookup;

public:
	LogServer() = default;

	void addLog(int logId, long timestamp, int severity, std::string payload) {
		auto it = lookup.find(logId);
		if (it != lookup.end()) {
			timeRegistry.erase(it->second);
			lookup.erase(it);
		}
		else if (timeRegistry.size() >= (size_t)MAX_LOGS) {
			auto OldestLogIt = timeRegistry.begin();
			lookup.erase(OldestLogIt->LogId);
			timeRegistry.erase(OldestLogIt);
		}

		Log newLog = { logId, timestamp, severity, payload };
		auto insertResult = timeRegistry.insert(newLog);
		lookup[logId] = insertResult.first;
	};

	bool removeLog(int logId) {
		auto it = lookup.find(logId);
		if (it == lookup.end()) {
			return false;
		}
		timeRegistry.erase(it->second);
		lookup.erase(it);
		return true;

	};

	int countLogsInWindow(long startTime, long endTime) const {

		if (startTime > endTime) {
			return 0;
		}

		Log startDummy = { INT_MIN, startTime, 0, "" };
		Log endDummy = { INT_MAX, endTime, 0, "" };

		auto startIt = timeRegistry.lower_bound(startDummy);
		auto endIt = timeRegistry.upper_bound(endDummy);
		int count = 0;

		while (startIt != endIt) {
			++startIt;
			++count;
		}
		return count;
	};

	int countLogsBySeverity(int severity, long startTime, long endTime) const {
		if (startTime < endTime) {
			return 0;
		}

		Log startDummy = { INT_MIN, startTime, 0, "" };
		Log endDummy = { INT_MAX, endTime, 0, "" };

		auto startIt = timeRegistry.lower_bound(startDummy);
		auto endIt = timeRegistry.upper_bound(endDummy);
		int count = 0;

		while (startIt != endIt) {
			if (startIt->severity == severity) {
				++count;
			}
			++startIt;
		}
		return count;
	};
	std::vector<Log> getLogsSince(long timestamp, int maxCount) const {
		vector<Log> result;
		if (maxCount < 0) {
			return result;
		}

		Log startDummy = { INT_MIN, timestamp, 0, "" };
		auto StartIt = timeRegistry.lower_bound(startDummy);

		while (StartIt != timeRegistry.end() && (int)result.size() < maxCount) {
			result.push_back(*StartIt);
			++StartIt;
		}

		return result;
	};

	Log getLogById(int logId) const {
		auto id = lookup.find(logId);
		if (id == lookup.end()) {
			throw runtime_error("There is no log avaliable with this ID");
		}
		return *(id->second);
	};

};

int main() {
	// Test 1: Add and retrieve
	{
		LogServer s;
		s.addLog(1, 100, 3, "hello");
		assert(s.getLogById(1).payload == "hello");
		cout << "Test 1 passed" << endl;
	}

	// Test 2: Remove existing
	{
		LogServer s;
		s.addLog(1, 100, 3, "hello");
		assert(s.removeLog(1) == true);
		cout << "Test 2 passed" << endl;
	}

	// Test 3: Remove non-existent
	{
		LogServer s;
		assert(s.removeLog(1) == false);
		assert(s.removeLog(999) == false);
		cout << "Test 3 passed" << endl;
	}

	// Test 4: Duplicate logId replaces
	{
		LogServer s;
		s.addLog(2, 200, 1, "first");
		s.addLog(2, 300, 5, "second");
		assert(s.getLogById(2).payload == "second");
		assert(s.getLogById(2).timestamp == 300);
		cout << "Test 4 passed" << endl;
	}

	// Test 5: Window count
	{
		LogServer s;
		s.addLog(10, 100, 1, "a");
		s.addLog(11, 200, 2, "b");
		s.addLog(12, 300, 3, "c");
		assert(s.countLogsInWindow(100, 300) == 3);
		assert(s.countLogsInWindow(150, 250) == 1);
		assert(s.countLogsInWindow(400, 500) == 0);
		cout << "Test 5 passed" << endl;
	}

	// Test 6: Invalid window
	{
		LogServer s;
		s.addLog(10, 100, 1, "a");
		assert(s.countLogsInWindow(500, 100) == 0);
		cout << "Test 6 passed" << endl;
	}

	// Test 7: Severity filter
	{
		LogServer s;
		s.addLog(10, 100, 1, "a");
		s.addLog(11, 200, 2, "b");
		s.addLog(12, 300, 3, "c");
		assert(s.countLogsBySeverity(2, 100, 300) == 1);
		assert(s.countLogsBySeverity(99, 100, 300) == 0);
		cout << "Test 7 passed" << endl;
	}

	// Test 8: getLogsSince
	{
		LogServer s;
		s.addLog(10, 100, 1, "a");
		s.addLog(11, 200, 2, "b");
		s.addLog(12, 300, 3, "c");
		auto logs = s.getLogsSince(150, 10);
		assert(logs.size() == 2);
		assert(logs[0].timestamp == 200);
		assert(logs[1].timestamp == 300);
		cout << "Test 8 passed" << endl;
	}

	// Test 9: getLogsSince with maxCount
	{
		LogServer s;
		s.addLog(10, 100, 1, "a");
		s.addLog(11, 200, 2, "b");
		s.addLog(12, 300, 3, "c");
		auto logs = s.getLogsSince(100, 2);
		assert(logs.size() == 2);
		cout << "Test 9 passed" << endl;
	}

	cout << "\nAll tests passed" << endl;
	return 0;
}