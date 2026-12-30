#include <bits/stdc++.h>
using namespace std;

// Segment tree com o menor e o maior valor de cada trecho.
struct MinMax {
    int n;
    vector<int> menor, maior;  // folhas em n..2n-1

    MinMax(const vector<int>& v)
        : n(v.size()), menor(2 * n), maior(2 * n) {
        for (int i = 0; i < n; i++) menor[n + i] = maior[n + i] = v[i];
        for (int no = n - 1; no >= 1; no--) junta(no);
    }
    void junta(int no) {
        menor[no] = min(menor[2 * no], menor[2 * no + 1]);
        maior[no] = max(maior[2 * no], maior[2 * no + 1]);
    }
    void troca(int i, int valor) {
        i += n;
        menor[i] = maior[i] = valor;
        for (i /= 2; i >= 1; i /= 2) junta(i);
    }
    // Menor e maior valor em [l, r), com índices a partir de 0.
    pair<int, int> consulta(int l, int r) {
        int mn = INT_MAX, mx = INT_MIN;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l % 2 == 1) {
                mn = min(mn, menor[l]);
                mx = max(mx, maior[l++]);
            }
            if (r % 2 == 1) {
                mn = min(mn, menor[--r]);
                mx = max(mx, maior[r]);
            }
        }
        return {mn, mx};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> p(n), pos(n + 1);  // pos[v]: onde está o valor v
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        pos[p[i]] = i;
    }
    MinMax arvore(p);
    while (m--) {
        int l, r;
        cin >> l >> r;
        auto [mn, mx] = arvore.consulta(l - 1, r);
        int i = pos[mn], j = pos[mx];
        swap(p[i], p[j]);
        swap(pos[mn], pos[mx]);
        arvore.troca(i, p[i]);
        arvore.troca(j, p[j]);
    }
    for (int i = 0; i < n; i++) cout << p[i] << " \n"[i == n - 1];
}
