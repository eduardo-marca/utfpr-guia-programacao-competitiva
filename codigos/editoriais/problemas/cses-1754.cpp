#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        bool ok = (a + b) % 3 == 0 && 2 * min(a, b) >= max(a, b);
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
