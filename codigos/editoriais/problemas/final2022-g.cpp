#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct P {
    ll x, y;
    P operator+(P o) const { return {x + o.x, y + o.y}; }
    P operator-(P o) const { return {x - o.x, y - o.y}; }
};
ll vet(P a, P b) { return a.x * b.y - a.y * b.x; }  // produto vetorial

// Multiplica todos os pontos por k. Com k < 0, o sentido não muda.
vector<P> escala(vector<P> p, ll k) {
    for (P& a : p) a = {k * a.x, k * a.y};
    return p;
}

// Soma de Minkowski de dois polígonos convexos em sentido anti-horário.
vector<P> minkowski(vector<P> a, vector<P> b) {
    auto baixo = [](P p, P q) {  // mais baixo; no empate, mais à esquerda
        return p.y < q.y || (p.y == q.y && p.x < q.x);
    };
    rotate(a.begin(), min_element(a.begin(), a.end(), baixo), a.end());
    rotate(b.begin(), min_element(b.begin(), b.end(), baixo), b.end());
    size_t n = a.size(), m = b.size(), i = 0, j = 0;
    vector<P> soma;
    while (i < n || j < m) {
        soma.push_back(a[i % n] + b[j % m]);
        P da = a[(i + 1) % n] - a[i % n], db = b[(j + 1) % m] - b[j % m];
        ll c = i == n ? -1 : j == m ? 1 : vet(da, db);
        if (c >= 0) i++;  // a aresta de a vem antes (ou empata)
        if (c <= 0) j++;
    }
    return soma;
}

// O ponto c está no polígono convexo p (com borda)?
bool dentro(const vector<P>& p, P c) {
    int n = p.size();
    P d = c - p[0];
    if (vet(p[1] - p[0], d) < 0 || vet(p[n - 1] - p[0], d) > 0) return false;
    int l = 1, r = n - 1;  // c está no ângulo entre p[l] e p[r]
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (vet(p[m] - p[0], d) >= 0) l = m;
        else r = m;
    }
    return vet(p[r] - p[l], c - p[l]) >= 0;
}

vector<P> ler() {
    int n;
    cin >> n;
    vector<P> p(n);
    for (P& a : p) cin >> a.x >> a.y;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<P> a = ler(), b = ler(), menores = ler();
    vector<P> meioC = minkowski(a, b);                          // 2c = a + b
    vector<P> meioA = minkowski(escala(a, 2), escala(b, -1));   // c = 2a - b
    vector<P> meioB = minkowski(escala(b, 2), escala(a, -1));   // c = 2b - a
    string resp;
    for (P c : menores) {
        bool ok = dentro(meioC, c + c) || dentro(meioA, c) || dentro(meioB, c);
        resp += ok ? 'Y' : 'N';
    }
    cout << resp << '\n';
}
