#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int MAX = 1'000'000;  // raiz de 10^12
    vector<bool> primo(MAX + 1, true);
    primo[0] = primo[1] = false;
    for (int p = 2; p * p <= MAX; p++)
        if (primo[p])
            for (int j = p * p; j <= MAX; j += p) primo[j] = false;

    int n;
    cin >> n;
    while (n--) {
        long long x;
        cin >> x;
        long long r = sqrtl(x);
        // Corrige um possível erro de arredondamento.
        while (r * r > x) r--;
        while ((r + 1) * (r + 1) <= x) r++;
        cout << (r * r == x && primo[r] ? "YES" : "NO") << '\n';
    }
}
