#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
 
int main() {
    int t;
    cin >> t;
 
    while (t--) {
        int n;
        cin >> n;
 
        vector<int> a(n + 1);   // 1-based indexing
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
        }
 
        vector<bool> visited(n + 1, false);
 
        // Go through each index
        for (int i = 1; i <= n; i++) {
 
            if (!visited[i]) {
 
                vector<int> indices;
                vector<int> values;
 
                int current = i;
 
                // Build the chain: i → 2i → 4i → ...
                while (current <= n && !visited[current]) {
                    visited[current] = true;
 
                    indices.push_back(current);
                    values.push_back(a[current]);
 
                    current = current * 2;
                }
 
                // Sort indices and values
                sort(indices.begin(), indices.end());
                sort(values.begin(), values.end());
 
                // Put smallest values at smallest indices
                for (int j = 0; j < indices.size(); j++) {
                    a[indices[j]] = values[j];
                }
            }
        }
 
        // Check if array is sorted
        bool sorted = true;
        for (int i = 1; i < n; i++) {
            if (a[i] > a[i + 1]) {
                sorted = false;
                break;
            }
        }
 
        if (sorted)
            cout << "YES\n";
        else
            cout << "NO\n";
    }
 
    return 0;
}