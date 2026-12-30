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
        vector<int> a(n);
        for (int& x : a) cin >> x;

        // Fixa o menor elemento m e mantém todos os múltiplos dele.
        int melhor = 0;
        for (int m : a) {
            int ficam = 0;
            for (int x : a) ficam += x % m == 0;
            melhor = max(melhor, ficam);
        }
        cout << n - melhor << '\n';
    }
}
