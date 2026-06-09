#include <bits/stdc++.h>
using namespace std;
long long divup(long long v, long long by) {
    return (v + by - 1) / by;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc;
    cin >> tc;
    while (tc--) {
        long long lines, a, b, wait;
        cin >> lines >> a >> b >> wait;
        long long plain = divup(lines, a + b);
        long long boosted;
        long long doneDuringSetup = a * wait;
        if (doneDuringSetup >= lines) {
            boosted = divup(lines, a);
        } else {
            boosted = wait + divup(lines - doneDuringSetup, a + 10 * b);
        }
        cout << min(plain, boosted) << '\n';
    }
    return 0;
}