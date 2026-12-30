#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()

// SBC 2025 A (A healthy menu): soma do maior valor de cada turma.
// O(n m).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vi maior(m, 0);
    for (int i = 0; i < n; i++)
        for (int& x : maior) {
            int g;
            cin >> g;
            x = max(x, g);
        }
    cout << accumulate(all(maior), 0LL) << '\n';
}
