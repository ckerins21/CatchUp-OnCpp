/*Problem: Equity Pricing Engine with Dividends

You are building a real - time pricing engine for equity futures.The engine receives baseline stock 
prices at various dates and dividend announcements.It must compute the projected forward price of 
the equity at any query date.

Model :

	A base price is set at specific days.The base price at day X is the most recent base price set 
	at any day less than or equal to X. Dividends are announced with a specific day and payout 
	amount.Each has a unique dividend ID. The projected price at day X = base price at day X, 
	minus the sum of all dividend payouts with day less than or equal to X.*/

#include <iostream>
#include <map>
#include <unordered_map>
#include <stdexcept>
#include <cassert>
#include <set>

using namespace std;


struct Dividend {
	long day;
	double amount;
	int dividendID;
};

class EquityPricingEngine {

	static constexpr int MAX_LOGS = 1000000;
	std::map<long, double> base_prices;
	std::map<std::pair<long, int>, Dividend> dividendsByDay;
	std::unordered_map<int, std::pair<long, int>> idToKey;

public:

	//Sets or updates the base price at the given day.
	void setBasePrice(long day, double price) {

		base_prices[day] = price;
	};

	//Adds a dividend. Guaranteed unique dividendId at insertion time.
	void addDividend(int dividendId, long day, double amount) {
        dividendsByDay[{day, dividendId}] = { day, amount, dividendId };
        idToKey[dividendId] = { day, dividendId };
    };

	//Updates an existing dividend. If dividendId does not exist, throws.
    void updateDividend(int dividendId, long newDay, double newAmount) {
        auto it = idToKey.find(dividendId);
        if (it == idToKey.end()) {
            throw runtime_error("Id does not exist");
        }
        dividendsByDay.erase(it->second);
        dividendsByDay[{newDay, dividendId}] = { newDay, newAmount, dividendId };
        it->second = { newDay, dividendId };
    }

	//Removes a dividend by ID. Returns true if removed.
	bool removeDividend(int dividendId) {
        auto it = idToKey.find(dividendId);
        if (it == idToKey.end()) {
            return false;
        }
        dividendsByDay.erase(it->second);
        idToKey.erase(it);
        return true;
    
    };

	//Returns the projected price at day X : latest base price at day less than or 
	// equal to X, minus sum of all dividends with day less than or equal to X.
	//If no base price has been set at any day less than or equal to X, throws.
	double getProjectedPrice(long day) const {
        
        auto It = base_prices.upper_bound(day);
        auto endIt = dividendsByDay.upper_bound({ day, INT_MAX });

        if (It == base_prices.begin()) throw runtime_error("No base price");
        double price = (--It)->second;
        
        for (auto it_start = dividendsByDay.begin(); it_start != endIt; ++it_start) {
            price -= it_start->second.amount;
        }

        return price;
    };

	//Returns the sum of projected prices across all days that have base prices 
	// or dividends within[startDay, endDay].
	double getForwardPriceRange(long startDay, long endDay) const {
        if (startDay > endDay) return 0;

        std::set<long> days;

        for (auto& [d, _] : base_prices) if (d >= startDay && d <= endDay) days.insert(d);
        for (auto& [key, _] : dividendsByDay) if (key.first >= startDay && key.first <= endDay) days.insert(key.first);

        double totalSum = 0;
        for (long d : days) {
            totalSum += getProjectedPrice(d);
        }

        return totalSum;
        
    }

};

int main() {
        // Test 1: Basic base price
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 50.0);
            assert(e.getProjectedPrice(100) == 50.0);
            assert(e.getProjectedPrice(200) == 50.0);
            std::cout << "Test 1 passed\n";
        }

        // Test 2: Base price replacement
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 50.0);
            e.setBasePrice(100, 60.0);
            assert(e.getProjectedPrice(100) == 60.0);
            std::cout << "Test 2 passed\n";
        }

        // Test 3: Dividend deduction
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 50.0);
            e.addDividend(1, 150, 5.0);
            assert(e.getProjectedPrice(100) == 50.0);
            assert(e.getProjectedPrice(150) == 45.0);
            assert(e.getProjectedPrice(200) == 45.0);
            std::cout << "Test 3 passed\n";
        }

        // Test 4: Multiple dividends
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 100.0);
            e.addDividend(1, 150, 5.0);
            e.addDividend(2, 200, 3.0);
            assert(e.getProjectedPrice(200) == 92.0);
            std::cout << "Test 4 passed\n";
        }

        // Test 5: Update dividend
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 100.0);
            e.addDividend(1, 150, 5.0);
            e.updateDividend(1, 150, 10.0);
            assert(e.getProjectedPrice(200) == 90.0);
            std::cout << "Test 5 passed\n";
        }

        // Test 6: Remove dividend
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 100.0);
            e.addDividend(1, 150, 5.0);
            assert(e.removeDividend(1) == true);
            assert(e.removeDividend(1) == false);
            assert(e.getProjectedPrice(200) == 100.0);
            std::cout << "Test 6 passed\n";
        }

        // Test 7: Query before base price throws
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 50.0);
            try {
                e.getProjectedPrice(50);
                assert(false);  // should not reach
            }
            catch (...) {
                std::cout << "Test 7 passed\n";
            }
        }

        // Test 8: Multiple dividends same day
        {
            EquityPricingEngine e;
            e.setBasePrice(100, 100.0);
            e.addDividend(1, 150, 3.0);
            e.addDividend(2, 150, 4.0);
            e.addDividend(3, 150, 5.0);
            assert(e.getProjectedPrice(200) == 88.0);
            std::cout << "Test 8 passed\n";
        }

        std::cout << "\nAll tests passed\n";
        return 0;
 }

