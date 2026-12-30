#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
using vi = vector<int>;
#define sz(x) (int)(x).size()

// SBC 2025 B (Baralho Alho): menor número de aplicações da permutação
// p que leva a em b. Ciclos + KMP + teorema chinês do resto. O(n) na
// prática.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vi a(n), b(n), p(n);
    for (int& x : a) cin >> x;
    for (int& x : b) cin >> x;
    for (int& x : p) cin >> x, x--;
    map<int, pii> cong;                // primo -> (potência, resto)
    vector<bool> visto(n, false);
    bool ok = true;
    for (int s = 0; s < n && ok; s++) {
        if (visto[s]) continue;
        vi ca, cb;                     // cartas do ciclo, na ordem de p
        for (int v = s; !visto[v]; v = p[v]) {
            visto[v] = true;
            ca.push_back(a[v]), cb.push_back(b[v]);
        }
        // b é a girado k vezes: procura a dentro de b b
        int m = sz(ca);
        vi pi(m, 0);
        for (int i = 1, k = 0; i < m; i++) {
            while (k > 0 && ca[i] != ca[k]) k = pi[k - 1];
            if (ca[i] == ca[k]) k++;
            pi[i] = k;
        }
        int per = m - pi[m - 1], giro = -1;
        if (m % per) per = m;          // período do ciclo inteiro
        for (int i = 0, k = 0; i < 2 * m - 1 && giro < 0; i++) {
            while (k > 0 && cb[i % m] != ca[k]) k = pi[k - 1];
            if (cb[i % m] == ca[k]) k++;
            if (k == m) giro = i - m + 1;
        }
        if (giro < 0) ok = false;
        // k = giro (mod per), separado em potências de primos
        for (int q = 2, r = per; r > 1 && ok; q++) {
            if (q * q > r) q = r;
            int pot = 1;
            while (r % q == 0) r /= q, pot *= q;
            if (pot == 1) continue;
            auto& [mod, resto] = cong.insert({q, {1, 0}}).first->second;
            ok = giro % min(mod, pot) == resto % min(mod, pot);
            if (pot > mod) mod = pot, resto = giro % pot;
        }
    }
    const ll LIM = 1000000000;
    ll x = 0, l = 1;                   // resposta = x (mod l)
    for (auto& [q, c] : cong) {
        if (!ok) break;
        auto [mod, resto] = c;
        if (l > LIM) {                 // só x ainda pode servir
            if (x % mod != resto) x = LIM + 1;
            if (x > LIM) break;
            continue;
        }
        while (x % mod != resto) x += l;   // no máximo mod passos
        l *= mod;
    }
    if (!ok) cout << "IMPOSSIVEL\n";
    else if (x > LIM) cout << "DEMAIS\n";
    else cout << x << '\n';
}
