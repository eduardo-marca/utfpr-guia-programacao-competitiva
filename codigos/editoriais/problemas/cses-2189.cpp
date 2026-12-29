#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x1, y1, x2, y2, x3, y3;
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;
        // Produto vetorial de p1p2 com p1p3.
        long long v = (x2 - x1) * (y3 - y1) - (y2 - y1) * (x3 - x1);
        if (v > 0) cout << "LEFT\n";
        else if (v < 0) cout << "RIGHT\n";
        else cout << "TOUCH\n";
    }
}
