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
        long long custo = 0;           // tudo comprado sem cupom
        long long barato = LLONG_MAX;  // menor A: preço de um cupom extra
        vector<long long> economia(n);
        for (auto& e : economia) {
            long long a, b;
            cin >> a >> b;
            custo += a;
            barato = min(barato, a);
            e = a - b;
        }
        sort(economia.rbegin(), economia.rend());

        long long melhor = custo;
        for (int k = 1; k <= n; k++) {
            // k produtos com cupom: os de maior economia. Os outros n - k
            // dão n - k cupons, e os que faltam são comprados.
            custo -= economia[k - 1];
            long long faltam = max(0, 2 * k - n);
            melhor = min(melhor, custo + faltam * barato);
        }
        cout << melhor << '\n';
    }
}
