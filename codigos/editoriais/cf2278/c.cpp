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
        for (int& v : a) cin >> v;
        int soma = accumulate(a.begin(), a.end(), 0);  // até 2 * 10^8

        // Existe núcleo com massa >= 2 fora das pontas?
        bool meio = false;
        for (int i = 1; i + 1 < n; i++) meio |= a[i] >= 2;

        if (soma == n) cout << -1 << '\n';           // todos valem 1
        else if (meio) cout << soma - 1 << '\n';     // só a última perde
        else cout << soma - (n - 1) << '\n';         // toda operação perde 1
    }
}
