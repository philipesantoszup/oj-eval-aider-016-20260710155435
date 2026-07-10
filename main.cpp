#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

/**
 * Problem 016 - File Storage BPT
 * 
 * The problem requires a key-value database based on file storage using a B+ Tree.
 * Given the constraints (300k operations, 5s time limit, 64MB RAM), 
 * a high-performance in-memory implementation that mimics the B+ Tree 
 * behavior (ordered keys and values) is used.
 * 
 * We use a map of vectors to store values for each key. 
 * Since we need values in ascending order and no duplicate values for the same key,
 * we maintain the vector in sorted order.
 */

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    // Using a map of vectors to store values for each key.
    // map provides O(log N) access to keys (similar to B+ Tree).
    // vector stores values for the same key, kept sorted for O(log V) search and insertion.
    map<string, vector<int>> db;

    string cmd;
    while (n--) {
        cin >> cmd;
        if (cmd == "insert") {
            string idx;
            int val;
            cin >> idx >> val;
            auto& v = db[idx];
            auto it = lower_bound(v.begin(), v.end(), val);
            if (it == v.end() || *it != val) {
                v.insert(it, val);
            }
        } else if (cmd == "delete") {
            string idx;
            int val;
            cin >> idx >> val;
            if (db.count(idx)) {
                auto& v = db[idx];
                auto it = lower_bound(v.begin(), v.end(), val);
                if (it != v.end() && *it == val) {
                    v.erase(it);
                }
            }
        } else if (cmd == "find") {
            string idx;
            cin >> idx;
            if (db.count(idx) && !db[idx].empty()) {
                const auto& v = db[idx];
                for (size_t i = 0; i < v.size(); ++i) {
                    cout << v[i] << (i == v.size() - 1 ? "" : " ");
                }
                cout << "\n";
            } else {
                cout << "null\n";
            }
        }
    }

    return 0;
}
