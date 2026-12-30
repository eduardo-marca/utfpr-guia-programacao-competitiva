#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    // p[i]: soma de A_1..A_i, ou seja, do bloco i de B.
    // pp[i]: soma dos i primeiros blocos.
    vector<long long> p(n + 1, 0), pp(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        p[i] = p[i - 1] + a;
        pp[i] = pp[i - 1] + p[i];
    }

    // Soma dos x primeiros elementos de B.
    auto prefixo = [&](long long x) {
        long long lo = 0, hi = n;  // maior k com k (k + 1) / 2 <= x
        while (lo < hi) {
            long long k = (lo + hi + 1) / 2;
            if (k * (k + 1) / 2 <= x) lo = k;
            else hi = k - 1;
        }
        // lo blocos inteiros e um pedaço do bloco seguinte.
        return pp[lo] + p[x - lo * (lo + 1) / 2];
    };

    while (q--) {
        long long l, r;
        cin >> l >> r;
        cout << prefixo(r) - prefixo(l - 1) << '\n';
    }
}
