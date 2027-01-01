#include <bits/stdc++.h>
using namespace std;

struct No {
    long long soma = 0;     // soma do trecho
    long long prefixo = 0;  // maior soma de prefixo (o vazio vale 0)
};

No junta(const No& e, const No& d) {
    return {e.soma + d.soma, max(e.prefixo, e.soma + d.prefixo)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    int t = 1;
    while (t < n) t *= 2;
    vector<No> arv(2 * t);  // as folhas ficam em t, t + 1, ...
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        arv[t + i] = {x, max(0LL, x)};
    }
    for (int i = t - 1; i >= 1; i--) {
        arv[i] = junta(arv[2 * i], arv[2 * i + 1]);
    }
    while (q--) {
        int tipo;
        cin >> tipo;
        if (tipo == 1) {
            int k;
            long long u;
            cin >> k >> u;
            int i = t + k - 1;
            arv[i] = {u, max(0LL, u)};
            for (i /= 2; i >= 1; i /= 2) {
                arv[i] = junta(arv[2 * i], arv[2 * i + 1]);
            }
        } else {
            int a, b;
            cin >> a >> b;
            No esq, dir;  // pedaços já juntados de cada lado
            int l = t + a - 1, r = t + b;
            while (l < r) {
                if (l % 2 == 1) esq = junta(esq, arv[l++]);
                if (r % 2 == 1) dir = junta(arv[--r], dir);
                l /= 2;
                r /= 2;
            }
            cout << junta(esq, dir).prefixo << '\n';
        }
    }
}
