#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2024 L (Latin Squares): só há solução se todos os ciclos das
// permutações de linhas e de colunas têm o mesmo tamanho d. Blocos d x d,
// cada um um quadrado cíclico. O(N^2 + T).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vi lin(n), col(n);
    iota(all(lin), 0), iota(all(col), 0);
    while (t--) {
        char c;
        int i, j;
        cin >> c >> i >> j;
        auto& v = c == 'R' ? lin : col;
        swap(v[i - 1], v[j - 1]);
    }
    set<int> tam;
    // (ciclo, posição no ciclo) de cada linha ou coluna
    auto ciclos = [&](const vi& p) {
        vector<pii> r(n, {-1, 0});
        int q = 0;
        for (int i = 0; i < n; i++) {
            if (r[i].first != -1) continue;
            int k = 0;
            for (int x = i; r[x].first == -1; x = p[x]) r[x] = {q, k++};
            tam.insert(k), q++;
        }
        return r;
    };
    auto a = ciclos(lin), b = ciclos(col);
    if (sz(tam) > 1) {
        cout << "*\n";
    } else {
        int d = *tam.begin(), blocos = n / d;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int x = (a[i].first + b[j].first) % blocos;
                int y = (a[i].second - b[j].second + d) % d;
                cout << x * d + y + 1 << ' ';
            }
            cout << '\n';
        }
    }
}
