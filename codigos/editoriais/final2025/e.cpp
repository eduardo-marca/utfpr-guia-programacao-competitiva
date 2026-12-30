#include <bits/stdc++.h>
using namespace std;
using vi = vector<int>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2025 E (Emergency Rations): mínimo em t de t + (caixas com mais de
// t). Só t = 0 e os tamanhos das caixas importam. Segment tree com soma em
// prefixo e mínimo global. O(Q log Q).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    vi x(q), t = {0};
    for (int& a : x) cin >> a, t.push_back(abs(a));
    sort(all(t));
    t.erase(unique(all(t)), t.end());
    int n = 1;
    while (n < sz(t)) n *= 2;
    // mn[no]: mínimo do trecho, sem contar o que está somado acima dele
    vi mn(2 * n, INT_MAX / 2), ad(2 * n, 0);
    for (int i = 0; i < sz(t); i++) mn[n + i] = t[i];
    for (int i = n - 1; i >= 1; i--) mn[i] = min(mn[2 * i], mn[2 * i + 1]);
    for (int a : x) {
        int i = lower_bound(all(t), abs(a)) - t.begin(), v = a > 0 ? 1 : -1;
        // soma v em t[0..i-1]: os irmãos à esquerda no caminho até a raiz
        for (int no = n + i; no > 1; no /= 2) {
            if (no & 1) mn[no - 1] += v, ad[no - 1] += v;
            mn[no / 2] = min(mn[no & ~1], mn[no | 1]) + ad[no / 2];
        }
        cout << mn[1] << ' ';
    }
    cout << '\n';
}
