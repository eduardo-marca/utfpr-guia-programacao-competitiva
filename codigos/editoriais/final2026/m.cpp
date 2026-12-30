#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()

// Final 2026 M (Moving Mountains): a[i] = quantos U há antes do i-ésimo D.
// A operação copia a[i+1] em a[i]. Cada altura comum aos dois perfis entra
// no perfil final se isso reduz o custo, sem depender das outras. O(N).
int main() {
    string p, q;
    cin >> p >> q;
    int n = sz(p) / 2;
    // ini[v], fim[v]: primeiro D com v letras U antes e o seguinte ao último.
    auto blocos = [&](const string& s) {
        vector<pii> b(n + 1, {-1, 0});
        int u = 0, d = 0;
        for (char c : s) {
            if (c == 'U') {
                b[u++].second = d;
            } else {
                if (b[u].first < 0) b[u].first = d;
                d++;
            }
        }
        return b;
    };
    vector<pii> a = blocos(p), b = blocos(q);
    ll custo = a[n].first + b[n].first;           // a altura n sempre entra
    for (int v = 1; v < n; v++) {
        if (a[v].first < 0 || b[v].first < 0) continue;
        // Com v no perfil, a altura seguinte só começa no menor dos fins.
        ll c = a[v].first + b[v].first - 2LL * min(a[v].second, b[v].second);
        custo += min(c, 0LL);
    }
    cout << custo << "\n";
}
