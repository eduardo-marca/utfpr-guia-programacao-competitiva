#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x0;
    cin >> n >> x0;
    int d = 0;  // gcd(0, a) = a
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        d = gcd(d, abs(x - x0));
    }
    cout << d << '\n';
}
