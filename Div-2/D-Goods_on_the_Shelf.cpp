#include<bits/stdc++.h>
using namespace std;
// bool neat(const vector<long long>& shelf) {
//     unordered_map<long long, int> seen;
//     long long last = -1;
//     int parts = 0;
//     for (long long item : shelf) {
//         if (item != last) {
//             seen[item]++;
//             if (seen[item] > 1) return false;
//             last = item;
//             parts++;
//         }
//     }
//     return true;
// }
// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int rounds;
//     cin >> rounds;
//     while (rounds--) {
//         int amount;
//         cin >> amount;
//         vector<long long> shelf(amount);
//         for (int i = 0; i < amount; i++) {
//             cin >> shelf[i];
//         }
//         if (neat(shelf)) {
//             cout << "YES\n";
//             continue;
//         }
//         vector<int> spots;
//         for (int i = 0; i < amount; i++) {
//             for (int j = i + 1; j < amount; j++) {
//                 swap(shelf[i], shelf[j]);
//                 if (neat(shelf)) {
//                     cout << "YES\n";
//                     goto done;
//                 }
//                 swap(shelf[i], shelf[j]);
//             }
//         }
//         cout << "NO\n";
//         done:;
//     }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int packRuns;
    cin >> packRuns;

    while (packRuns--) {
        int shelfLen;
        cin >> shelfLen;

        vector<long long> raw(shelfLen + 1), labels;
        labels.reserve(shelfLen);

        for (int place = 1; place <= shelfLen; place++) {
            cin >> raw[place];
            labels.push_back(raw[place]);
        }

        sort(labels.begin(), labels.end());
        labels.erase(unique(labels.begin(), labels.end()), labels.end());

        int kinds = labels.size();
        vector<vector<int>> spots(kinds);
        vector<int> owner(shelfLen + 1);

        for (int place = 1; place <= shelfLen; place++) {
            int id = lower_bound(labels.begin(), labels.end(), raw[place]) - labels.begin();
            owner[place] = id;
            spots[id].push_back(place);
        }

        vector<int> broken;
        vector<long long> sumPos(kinds, 0);

        for (int id = 0; id < kinds; id++) {
            for (int place : spots[id]) sumPos[id] += place;

            int cnt = spots[id].size();

            if (spots[id].back() - spots[id].front() + 1 != cnt) {
                broken.push_back(id);
            }
        }

        if (broken.empty()) {
            cout << "YES\n";
            continue;
        }

        if ((int)broken.size() > 2) {
            cout << "NO\n";
            continue;
        }

        auto fits = [&](int id, int removed, int added) {
            auto &v = spots[id];
            int cnt = v.size();

            if (cnt == 1) return true;

            int low = (removed == v.front() ? v[1] : v.front());
            int high = (removed == v.back() ? v[cnt - 2] : v.back());

            low = min(low, added);
            high = max(high, added);

            return high - low + 1 == cnt;
        };

        auto choices = [&](int id, int removed) {
            vector<int> out;
            auto &v = spots[id];
            int cnt = v.size();

            if (cnt == 1) return out;

            int low = (removed == v.front() ? v[1] : v.front());
            int high = (removed == v.back() ? v[cnt - 2] : v.back());
            long long width = high - low + 1LL;

            if (width > cnt) return out;

            if (width == cnt) {
                long long miss = 1LL * (low + high) * width / 2 - (sumPos[id] - removed);
                out.push_back((int)miss);
            } else if (width == cnt - 1) {
                out.push_back(low - 1);
                out.push_back(high + 1);
            }

            vector<int> kept;

            for (int place : out) {
                if (place >= 1 && place <= shelfLen && place != removed && owner[place] != id) {
                    kept.push_back(place);
                }
            }

            return kept;
        };

        auto possible = [&](int mainId, int forcedId) {
            for (int from : spots[mainId]) {
                vector<int> cand = choices(mainId, from);

                for (int to : cand) {
                    int otherId = owner[to];

                    if (forcedId != -1 && otherId != forcedId) continue;
                    if (fits(otherId, to, from)) return true;
                }
            }

            return false;
        };

        bool answer;

        if ((int)broken.size() == 1) {
            answer = possible(broken[0], -1);
        } else {
            answer = possible(broken[0], broken[1]) || possible(broken[1], broken[0]);
        }

        cout << (answer ? "YES\n" : "NO\n");
    }
    return 0;
}