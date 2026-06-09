#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int rounds;
    cin >> rounds;
    while (rounds--) {
        int size, limit;
        string text;
        cin >> size >> limit;
        cin >> text;
        vector<int> leftOpen(size + 1, 0), rightClose(size + 1, 0);
        for (int pos = 0; pos < size; pos++) {
            leftOpen[pos + 1] = leftOpen[pos] + (text[pos] == '(');
        }
        for (int pos = size - 1; pos >= 0; pos--) {
            rightClose[pos] = rightClose[pos + 1] + (text[pos] == ')');
        }
        int border = 0;
        int smallest = size + 1;
        for (int gap = 0; gap <= size; gap++) {
            int current = leftOpen[gap] + rightClose[gap];
            if (current < smallest) {
                smallest = current;
                border = gap;
            }
        }
        int eraseLeft = min(limit, smallest);
        string answer(size, '0');
        for (int pos = 0; pos < size && eraseLeft > 0; pos++) {
            bool badLeft = pos < border && text[pos] == '(';
            bool badRight = pos >= border && text[pos] == ')';
            if (badLeft || badRight) {
                answer[pos] = '1';
                eraseLeft--;
            }
        }
        cout << answer << '\n';
    }
    return 0;
}