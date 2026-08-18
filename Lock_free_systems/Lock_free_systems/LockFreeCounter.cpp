#include <atomic>
#include <thread>
#include <vector>
#include <iostream>

class LockFreeCounter {
	std::atomic<long long> count_{ 0 };
public:
    // increment by N atomically
    // 1) Taking a snapshot of the current value using count_.load
    // 2) Writing a while loop using count_.compare_exchange_weka(). It should try
    // to change the value from the snapshot
    void add(long long n) {
        long long expected = count_.load(std::memory_order_relaxed);
        while (!count_.compare_exchange_weak(
            expected, expected + n,
            std::memory_order_release,
            std::memory_order_relaxed)) {
            // expected was reloaded by failed CAS, retry
        }
    }
    // 3) return the count using the memory order aquire
    long long get() const { return count_.load(std::memory_order_acquire); }
};

int main() {
    LockFreeCounter counter;
    std::vector<std::thread> threads;

    //Going to launch 4 threads, each adding 1 to the counter 1,000,000 times

    for (int t = 0; t < 4; ++t) {
        threads.emplace_back([&counter]() {
            for (int i = 0; i < 1000000; ++i) {
                counter.add(1);
            }

            });
    }

    //wait for the threads to finish
    for (auto& thread : threads) {
        thread.join();

    }

    std::cout << "Final count: " << counter.get() << "\n";
    return 0;
}