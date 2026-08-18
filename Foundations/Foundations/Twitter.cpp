#include <iostream>
#include <vector>
#include <unordered_set>
#include <queue>

using namespace std;

using namespace std;

class Twitter {
private:
    int timestamp;

    // Fixed-size vectors eliminate hash map overhead since IDs are <= 500
    // Each tweet is stored as a pair: {timestamp, tweetId}
    vector<vector<pair<int, int>>> userTweets;
    vector<unordered_set<int>> following;

public:
    Twitter() : timestamp(0), userTweets(501), following(501) {}

    void postTweet(int userId, int tweetId) {
        userTweets[userId].push_back({ timestamp++, tweetId });
    }

    vector<int> getNewsFeed(int userId) {
        // A min-heap to efficiently track the 10 most recent tweets
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;

        // 1. Gather the user's own recent tweets (at most the last 10)
        const auto& ownTweets = userTweets[userId];
        int n = ownTweets.size();
        for (int i = max(0, n - 10); i < n; ++i) {
            minHeap.push(ownTweets[i]);
            if (minHeap.size() > 10) minHeap.pop();
        }

        // 2. Gather recent tweets from everyone the user follows
        for (int followeeId : following[userId]) {
            const auto& fTweets = userTweets[followeeId];
            int fn = fTweets.size();
            for (int i = max(0, fn - 10); i < fn; ++i) {
                minHeap.push(fTweets[i]);
                if (minHeap.size() > 10) minHeap.pop();
            }
        }

        // 3. Extract from the heap and reverse to get the most recent first
        vector<int> feed;
        while (!minHeap.empty()) {
            feed.push_back(minHeap.top().second);
            minHeap.pop();
        }
        reverse(feed.begin(), feed.end());

        return feed;
    }

    void follow(int followerId, int followeeId) {
        if (followerId != followeeId) {
            following[followerId].insert(followeeId);
        }
    }

    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};

int main() {
    Twitter twitter;

    twitter.postTweet(1, 5);
    cout << "Feed user 1 (Expected: 5): ";
    for (int id : twitter.getNewsFeed(1)) cout << id << " ";
    cout << "\n";

    twitter.follow(1, 2);
    twitter.postTweet(2, 6);
    cout << "Feed user 1 (Expected: 6 5): ";
    for (int id : twitter.getNewsFeed(1)) cout << id << " ";
    cout << "\n";

    twitter.unfollow(1, 2);
    cout << "Feed user 1 (Expected: 5): ";
    for (int id : twitter.getNewsFeed(1)) cout << id << " ";
    cout << "\n";

    return 0;
}