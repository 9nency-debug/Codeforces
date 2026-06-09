#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc;
    cin >> tc;
    while (tc--) {
        int len;
        cin >> len;
        if (len == 2) {
            cout << "1 2 1 1 2 2 1 2\n";
            continue;
        }
        vector<int> moveBy = {0, 0, 1, 3};
        for (int shift : moveBy) {
            shift %= len;
            for (int pos = 0; pos < len; pos++) {
                int val = (pos - shift + len) % len + 1;
                cout << val << ' ';
            }
        }
        cout << '\n';
    }
    return 0;
}