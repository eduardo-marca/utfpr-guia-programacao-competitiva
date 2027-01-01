#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> h(n);
    for (int& x : h) cin >> x;
    sort(h.begin(), h.end());
    int melhor = INT_MAX;
    // Cada grupo de k árvores vizinhas na ordem das alturas.
    for (int i = 0; i + k - 1 < n; i++) {
        melhor = min(melhor, h[i + k - 1] - h[i]);
    }
    cout << melhor << '\n';
}
