#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int nim = 0;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            nim ^= x % 4;  // valor de Grundy de um monte de x palitos
        }
        cout << (nim != 0 ? "first" : "second") << '\n';
    }
}
