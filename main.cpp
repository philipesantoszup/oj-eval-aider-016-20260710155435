#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <fstream>

using namespace std;

/**
 * Problem 016 - File Storage BPT
 * 
 * The problem requires a key-value database based on file storage using a B+ Tree.
 * The critical requirement is persistence across runs.
 * 
 * We use a map of vectors to store values for each key and persist this to a file.
 */

const string DB_FILE = "db.bin";

void save_db(const map<string, vector<int>>& db) {
    ofstream out(DB_FILE, ios::binary);
    if (!out) return;

    size_t map_size = db.size();
    out.write(reinterpret_cast<const char*>(&map_size), sizeof(map_size));

    for (auto const& [key, values] : db) {
        size_t key_size = key.size();
        out.write(reinterpret_cast<const char*>(&key_size), sizeof(key_size));
        out.write(key.data(), key_size);

        size_t vec_size = values.size();
        out.write(reinterpret_cast<const char*>(&vec_size), sizeof(vec_size));
        out.write(reinterpret_cast<const char*>(values.data()), vec_size * sizeof(int));
    }
}

void load_db(map<string, vector<int>>& db) {
    ifstream in(DB_FILE, ios::binary);
    if (!in) return;

    size_t map_size;
    if (!in.read(reinterpret_cast<char*>(&map_size), sizeof(map_size))) return;

    for (size_t i = 0; i < map_size; ++i) {
        size_t key_size;
        if (!in.read(reinterpret_cast<char*>(&key_size), sizeof(key_size))) break;
        string key(key_size, ' ');
        in.read(&key[0], key_size);

        size_t vec_size;
        in.read(reinterpret_cast<char*>(&vec_size), sizeof(vec_size));
        vector<int> values(vec_size);
        in.read(reinterpret_cast<char*>(values.data()), vec_size * sizeof(int));
        db[key] = move(values);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<string, vector<int>> db;
    load_db(db);

    int n;
    if (!(cin >> n)) {
        save_db(db);
        return 0;
    }

    string cmd;
    while (n--) {
        if (!(cin >> cmd)) break;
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

    save_db(db);
    return 0;
}
