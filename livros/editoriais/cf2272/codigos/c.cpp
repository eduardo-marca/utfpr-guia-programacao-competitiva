#include <bits/stdc++.h>
using namespace std;

// Menor número de células extras para que toda célula preta tenha outra
// célula preta a distância no máximo k.
int extras(const vector<long long>& a, long long k) {
    int n = a.size();
    auto isolada = [&](int i) {
        bool esq = i > 0 && a[i] - a[i - 1] <= k;
        bool dir = i + 1 < n && a[i + 1] - a[i] <= k;
        return !esq && !dir;
    };
    int total = 0;
    for (int i = 0; i < n; i++) {
        if (!isolada(i)) continue;
        total++;
        // A mesma célula extra também serve à próxima, se couber entre as
        // duas e a próxima precisar.
        if (i + 1 < n && isolada(i + 1) && a[i + 1] - a[i] <= 2 * k) i++;
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, x;
        cin >> n >> x;
        vector<long long> a(n);
        for (auto& v : a) cin >> v;

        // Com k = 10^9 ninguém fica isolado, então a resposta existe.
        long long lo = 1, hi = 1000000000;
        while (lo < hi) {
            long long k = (lo + hi) / 2;
            if (extras(a, k) <= x) hi = k;
            else lo = k + 1;
        }
        cout << lo << '\n';
    }
}
