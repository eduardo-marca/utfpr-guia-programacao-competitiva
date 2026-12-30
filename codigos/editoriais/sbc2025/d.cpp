#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2025 D (Dominoes): subconjuntos de peças que formam uma trilha
// (conexos, com no máximo dois números de grau ímpar). Pré-calcula para
// as 21 peças e soma sobre subconjuntos. O(21 * 2^21 + entrada).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int P = 21;
    int num[6][6];
    vector<pii> peca;
    for (int a = 0; a < 6; a++)
        for (int b = a; b < 6; b++) num[a][b] = sz(peca), peca.push_back({a, b});
    vi qtd(1 << P, 0);
    for (int s = 1; s < 1 << P; s++) {
        int adj[6] = {}, impar = 0, usados = 0;
        for (int r = s; r; r &= r - 1) {
            auto [a, b] = peca[__builtin_ctz(r)];
            adj[a] |= 1 << b, adj[b] |= 1 << a;
            impar ^= (1 << a) ^ (1 << b);
            usados |= (1 << a) | (1 << b);
        }
        if (__builtin_popcount(impar) > 2) continue;
        int comp = usados & -usados;       // cresce até parar de mudar
        for (int i = 0; i < 6; i++)
            for (int v = 0; v < 6; v++)
                if (comp >> v & 1) comp |= adj[v];
        qtd[s] = comp == usados;
    }
    for (int i = 0; i < P; i++)
        for (int s = 0; s < 1 << P; s++)
            if (s >> i & 1) qtd[s] += qtd[s ^ (1 << i)];
    int t;
    cin >> t;
    while (t--) {
        int n, s = 0;
        cin >> n;
        while (n--) {
            int a, b;
            cin >> a >> b;
            s |= 1 << num[a - 1][b - 1];
        }
        cout << qtd[s] << '\n';
    }
}
