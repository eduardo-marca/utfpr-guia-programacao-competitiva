#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) cin >> x[i] >> y[i];
    set<pair<int, int>> magias;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            int dx = x[j] - x[i], dy = y[j] - y[i];
            int g = gcd(dx, dy);  // positivo, mesmo com dx ou dy negativo
            magias.insert({dx / g, dy / g});
        }
    }
    cout << magias.size() << '\n';
}
