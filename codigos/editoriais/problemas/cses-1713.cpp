#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX = 1'000'000;
    // Cada d é divisor de d, 2d, 3d, ...
    vector<int> divisores(MAX + 1, 0);
    for (int d = 1; d <= MAX; d++)
        for (int v = d; v <= MAX; v += d) divisores[v]++;

    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        cout << divisores[x] << '\n';
    }
}
