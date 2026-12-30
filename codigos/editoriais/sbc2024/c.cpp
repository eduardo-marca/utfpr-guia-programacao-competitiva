#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// SBC 2024 C (Casal do BipBop): valor esperado do maior prefixo comum
// de dois sufixos sorteados = soma de ocorrências^2 / n^2, sobre as
// substrings distintas. Autômato de sufixos com map. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<map<int, int>> prox(1);
    vi len = {0}, link = {-1};
    vll cnt = {0};
    int ultimo = 0;
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        int cur = sz(len), p = ultimo;
        len.push_back(i + 1), link.push_back(0), cnt.push_back(1);
        prox.emplace_back();
        for (; p != -1 && !prox[p].count(c); p = link[p]) prox[p][c] = cur;
        if (p != -1) {
            int q = prox[p][c];
            if (len[p] + 1 != len[q]) {      // clona o estado q
                int cl = sz(len);
                len.push_back(len[p] + 1), link.push_back(link[q]);
                cnt.push_back(0);
                map<int, int> copia = prox[q];
                prox.push_back(copia);
                for (; p != -1 && prox[p][c] == q; p = link[p]) prox[p][c] = cl;
                link[q] = cl;
                q = cl;
            }
            link[cur] = q;
        }
        ultimo = cur;
    }
    vi ordem(sz(len) - 1);
    iota(all(ordem), 1);
    sort(all(ordem), [&](int a, int b) { return len[a] > len[b]; });
    ll num = 0, den = (ll)n * n;
    for (int v : ordem) {
        cnt[link[v]] += cnt[v];
        num += (len[v] - len[link[v]]) * cnt[v] * cnt[v];
    }
    ll g = __gcd(num, den);
    cout << num / g << '/' << den / g << '\n';
}
