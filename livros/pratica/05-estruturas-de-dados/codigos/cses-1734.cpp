// CSES 1734 (Distinct Values Queries): número de valores distintos em
// x[a..b]. Offline: consultas ordenadas por b; ao avançar até a posição
// i, só a ÚLTIMA ocorrência de cada valor vale 1 na Fenwick. A resposta
// é a soma em [a, b]. O((n + q) log n).
// Cole aqui a árvore de Fenwick da apostila (fenwick.cpp):
#include "capitulos/05-estruturas-de-dados/codigos/fenwick.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vi x(n);
    for (int& v : x) cin >> v;
    vector<array<int, 3>> qs(q);        // {b, a, índice}, base 0
    for (int i = 0; i < q; i++) {
        cin >> qs[i][1] >> qs[i][0];
        qs[i][0]--, qs[i][1]--, qs[i][2] = i;
    }
    sort(all(qs));
    Fenwick f(n);
    map<int, int> ultima;               // última posição de cada valor
    vi resp(q);
    int i = 0;
    for (auto [b, a, k] : qs) {
        for (; i <= b; i++) {           // inclui as posições até b
            auto it = ultima.find(x[i]);
            if (it != ultima.end()) f.add(it->second, -1);
            ultima[x[i]] = i;
            f.add(i, 1);
        }
        resp[k] = f.soma(a, b);
    }
    for (int r : resp) cout << r << '\n';
}
