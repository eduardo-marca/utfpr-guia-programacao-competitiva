#include <bits/stdc++.h>
using namespace std;

typedef pair<long long, long long> Ponto;

// Positivo se a -> b -> c vira à esquerda, zero se estão na mesma reta.
long long vira(Ponto a, Ponto b, Ponto c) {
    return (b.first - a.first) * (c.second - a.second) -
           (b.second - a.second) * (c.first - a.first);
}

// Metade do fecho, na ordem em que os pontos são dados.
vector<Ponto> metade(const vector<Ponto>& p) {
    vector<Ponto> h;
    for (Ponto c : p) {
        // Só tira quem vira à direita: os alinhados ficam.
        while (h.size() >= 2 && vira(h[h.size() - 2], h.back(), c) < 0)
            h.pop_back();
        h.push_back(c);
    }
    h.pop_back();  // o último ponto é o primeiro da outra metade
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Ponto> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    sort(p.begin(), p.end());

    vector<Ponto> fecho = metade(p);  // parte de baixo
    reverse(p.begin(), p.end());
    for (Ponto q : metade(p)) fecho.push_back(q);  // parte de cima

    cout << fecho.size() << '\n';
    for (auto [x, y] : fecho) cout << x << ' ' << y << '\n';
}
