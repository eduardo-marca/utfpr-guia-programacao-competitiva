#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

// Segment tree com soma em intervalo e mínimo em intervalo. A soma feita em
// um nó fica guardada nele (extra), sem descer para os filhos.
struct SegTree {
    int n;
    vector<long long> mn, extra;
    SegTree(int n) : n(n), mn(4 * n, 0), extra(4 * n, 0) {}

    // Soma v às posições de l a r.
    void soma(int l, int r, long long v) { soma(1, 0, n - 1, l, r, v); }
    // Menor valor entre as posições de l a r.
    long long minimo(int l, int r) { return minimo(1, 0, n - 1, l, r); }

  private:
    void soma(int no, int a, int b, int l, int r, long long v) {
        if (r < a || b < l) return;
        if (l <= a && b <= r) {
            mn[no] += v;
            extra[no] += v;
            return;
        }
        int m = (a + b) / 2;
        soma(2 * no, a, m, l, r, v);
        soma(2 * no + 1, m + 1, b, l, r, v);
        mn[no] = min(mn[2 * no], mn[2 * no + 1]) + extra[no];
    }
    long long minimo(int no, int a, int b, int l, int r) {
        if (r < a || b < l) return INF;
        if (l <= a && b <= r) return mn[no];
        int m = (a + b) / 2;
        return min(minimo(2 * no, a, m, l, r),
                   minimo(2 * no + 1, m + 1, b, l, r)) + extra[no];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;

    // dp[i]: menor custo para dividir os i primeiros elementos.
    // Posição l da árvore: dp[l] + max(a[l..r]) - min(a[l..r]), o custo
    // quando o último trecho começa em l e termina no r atual.
    vector<long long> dp(n + 1, INF);
    dp[0] = 0;
    SegTree arv(n);
    vector<int> maxs, mins;  // pilhas monotônicas de índices
    for (int r = 0; r < n; r++) {
        arv.soma(r, r, dp[r]);  // o trecho que começa em r tem custo 0

        // Os começos de pilha[k - 1] + 1 até pilha[k] têm como máximo (ou
        // mínimo) o valor a[pilha[k]]. Quem sai da pilha passa a ter a[r].
        while (!maxs.empty() && a[maxs.back()] <= a[r]) {
            int fim = maxs.back();
            maxs.pop_back();
            int ini = maxs.empty() ? 0 : maxs.back() + 1;
            arv.soma(ini, fim, a[r] - a[fim]);
        }
        maxs.push_back(r);
        while (!mins.empty() && a[mins.back()] >= a[r]) {
            int fim = mins.back();
            mins.pop_back();
            int ini = mins.empty() ? 0 : mins.back() + 1;
            arv.soma(ini, fim, a[fim] - a[r]);
        }
        mins.push_back(r);

        // O último trecho tem pelo menos 2 elementos: começa até r - 1.
        if (r >= 1) dp[r + 1] = arv.minimo(0, r - 1);
    }
    cout << dp[n] << '\n';
}
