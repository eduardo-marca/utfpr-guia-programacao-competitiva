#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2023 A (Analyzing Contracts): cada cliente é uma função dos
// fornecedores. Em ordem, duas delas se cruzam no máximo uma vez: Li Chao
// tree, com cada cliente só no intervalo em que dá lucro. O(Q log^2 N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    vll s(n), p(n);
    for (int i = 0; i < n; i++) cin >> s[i] >> p[i];
    vector<pll> cli = {{0, 0}};           // cliente 0: nenhum
    auto lucro = [&](int c, int i) {
        return c ? (cli[c].second - p[i]) * (cli[c].first - s[i] + 1) : 0LL;
    };
    vi t(4 * n, 0);
    // Insere c no nó, que ele cobre inteiro.
    auto desce = [&](int no, int l, int r, int c) {
        while (true) {
            int m = (l + r) / 2;
            if (lucro(c, m) > lucro(t[no], m)) swap(c, t[no]);
            if (l == r) return;
            // O perdedor ainda pode ganhar em um dos lados.
            if (lucro(c, l) > lucro(t[no], l)) no = 2 * no, r = m;
            else if (lucro(c, r) > lucro(t[no], r)) no = 2 * no + 1, l = m + 1;
            else return;
        }
    };
    function<void(int, int, int, int, int, int)> poe =
        [&](int no, int l, int r, int a, int b, int c) {
            if (b < l || r < a) return;
            if (a <= l && r <= b) return desce(no, l, r, c);
            int m = (l + r) / 2;
            poe(2 * no, l, m, a, b, c), poe(2 * no + 1, m + 1, r, a, b, c);
        };
    cin >> q;
    while (q--) {
        char tipo;
        cin >> tipo;
        if (tipo == 'c') {
            ll e, g;
            cin >> e >> g;
            cli.push_back({e, g});
            // Lucro positivo: s[i] <= e (prefixo) e p[i] < g (sufixo).
            int b = upper_bound(all(s), e) - s.begin() - 1;
            int a = partition_point(all(p), [&](ll x) { return x >= g; }) -
                    p.begin();
            if (a <= b) poe(1, 0, n - 1, a, b, sz(cli) - 1);
        } else {
            int i;
            cin >> i;
            i--;
            ll melhor = 0;
            int no = 1, l = 0, r = n - 1;
            while (true) {
                melhor = max(melhor, lucro(t[no], i));
                if (l == r) break;
                int m = (l + r) / 2;
                if (i <= m) no = 2 * no, r = m;
                else no = 2 * no + 1, l = m + 1;
            }
            cout << melhor << "\n";
        }
    }
}
