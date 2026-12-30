#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Pt {
    ll x, y;
    Pt operator+(Pt o) const { return {x + o.x, y + o.y}; }
    Pt operator-(Pt o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ll k) const { return {x * k, y * k}; }
    bool operator<(Pt o) const { return tie(x, y) < tie(o.x, o.y); }
    bool operator==(Pt o) const { return x == o.x && y == o.y; }
};
ll cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }

// Fecho convexo anti-horário, a partir do menor (x, y) e sem pontos
// colineares. Aceita pontos repetidos; pode devolver 1 ou 2 pontos.
vector<Pt> fecho(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() == 1) return p;
    vector<Pt> h;
    for (int lado = 0; lado < 2; lado++) {  // parte de baixo e de cima
        size_t base = h.size();
        for (Pt a : p) {
            while (h.size() >= base + 2 &&
                   cross(h.back() - h[h.size() - 2], a - h.back()) <= 0)
                h.pop_back();
            h.push_back(a);
        }
        h.pop_back();  // é o primeiro ponto da outra parte
        reverse(p.begin(), p.end());
    }
    return h;
}

// Acrescenta a "saida" os vértices de a + b (soma de Minkowski). Os dois
// vêm de fecho(), então as arestas já estão em ordem de ângulo.
void minkowski(const vector<Pt>& a, const vector<Pt>& b, vector<Pt>& saida) {
    size_t n = a.size(), m = b.size(), i = 0, j = 0;
    while (i < n || j < m) {
        saida.push_back(a[i % n] + b[j % m]);
        ll c = i == n ? -1
             : j == m ? 1
             : cross(a[(i + 1) % n] - a[i], b[(j + 1) % m] - b[j]);
        if (c >= 0) i++;  // a aresta de a vem antes
        if (c <= 0) j++;  // paralelas: avançam as duas
    }
}

vector<Pt> escala(vector<Pt> p, ll k) {
    for (Pt& a : p) a = a * k;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll p, q;
    cin >> n >> p >> q;
    vector<Pt> pts(n);
    for (Pt& a : pts) cin >> a.x >> a.y;

    // Candidatos q * P_i + p * P_j, com i na metade esquerda e j na direita.
    vector<Pt> cand;
    // resolve(l, r) trata os pares de [l, r) e devolve o fecho do trecho.
    function<vector<Pt>(int, int)> resolve = [&](int l, int r) {
        if (r - l == 1) return vector<Pt>{pts[l]};
        int meio = (l + r) / 2;
        vector<Pt> esq = resolve(l, meio), dir = resolve(meio, r);
        minkowski(escala(esq, q), escala(dir, p), cand);
        esq.insert(esq.end(), dir.begin(), dir.end());
        return fecho(esq);
    };
    resolve(0, n);

    vector<Pt> h = fecho(cand);
    ll num = 0, den = 2 * (p + q) * (p + q);  // num: dobro da área
    for (size_t i = 1; i + 1 < h.size(); i++)
        num += cross(h[i] - h[0], h[i + 1] - h[0]);
    ll g = gcd(num, den);  // gcd(0, den) = den: a área 0 vira "0 1"
    cout << num / g << ' ' << den / g << '\n';
}
