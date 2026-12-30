#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// Final 2024 E (Evereth Expedition): completar uma sequência que sobe e
// depois desce. Os valores 1, 2, ..., N entram de fora para dentro, e cada
// valor legível só deixa dois estados. O(N).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi a(n + 2, 0), pos(n + 1, 0), leg(n + 2, 0);  // leg: prefixo de legíveis
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (a[i]) pos[a[i]] = i;
        leg[i] = leg[i - 1] + (a[i] != 0);
    }
    leg[n + 1] = leg[n];
    // posições l+1..r todas ilegíveis?
    auto livre = [&](int l, int r) { return l >= r || leg[r] == leg[l]; };
    // estado depois de pôr o valor v: quantos ficaram à esquerda
    struct Passo { int v, esq[2]; bool ok[2]; int de[2]; };
    vector<Passo> p = {{0, {0, 0}, {true, false}, {0, 0}}};
    for (int v = 1; v <= n; v++) {
        if (!pos[v]) continue;
        int x = pos[v];
        Passo ant = p.back(), q{v, {x, v - 1 - n + x}, {false, false}, {0, 0}};
        for (int f = 0; f < 2; f++)                // 0: v vai à esquerda
            for (int e = 0; e < 2; e++) {
                if (!ant.ok[e] || q.ok[f]) continue;
                int l1 = ant.esq[e], r1 = ant.v - l1;
                int l2 = q.esq[f], r2 = v - l2;
                if (l2 < l1 + (f == 0) || r2 < r1 + (f == 1)) continue;
                if (l2 + r2 > n || !livre(l1, l2 - (f == 0))) continue;
                if (!livre(n - r2 + (f == 1), n - r1)) continue;
                q.ok[f] = true, q.de[f] = e;
            }
        p.push_back(q);
    }
    int f = p.back().ok[0] ? 0 : 1;
    if (!p.back().ok[f]) {
        cout << "*\n";
    } else {
        // volta marcando quantos ficam à esquerda em cada trecho
        vi res(n + 1, 0);
        int fim = n, esq_fim = p.back().esq[f];    // depois do último: tudo
        esq_fim += n - p.back().v;                 // à esquerda
        for (int i = sz(p) - 1; i >= 0; i--) {
            int v = p[i].v, l = p[i].esq[f], r = v - l;
            for (int x = v + 1; x <= fim; x++)     // valores ilegíveis
                if (l < esq_fim) res[++l] = x;
                else res[n - r++] = x;
            if (!i) break;
            res[pos[v]] = v;
            fim = v - 1, esq_fim = p[i].esq[f] - (f == 0);
            f = p[i].de[f];
        }
        for (int i = 1; i <= n; i++) cout << res[i] << ' ';
        cout << '\n';
    }
}
