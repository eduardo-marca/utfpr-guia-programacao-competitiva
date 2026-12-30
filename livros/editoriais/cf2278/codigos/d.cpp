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
        vector<long long> a(n);
        for (auto& v : a) cin >> v;
        sort(a.begin(), a.end());

        // Travar k elementos equivale a mover só esses k, no outro sentido.
        long long mediana = a[n / 2], custo = 0;
        for (long long v : a) custo += abs(v - mediana);

        // Cada operação reduz a diferença máximo - mínimo em no máximo 1.
        cout << custo << ' ' << a.back() - a.front() << '\n';
    }
}
