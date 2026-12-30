#include <bits/stdc++.h>
using namespace std;

struct Ponto {
    long long x, y;
};

// Produto vetorial de ab com ac: > 0 se c está à esquerda de a -> b.
long long lado(Ponto a, Ponto b, Ponto c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// p está sobre o segmento ab?
bool noSegmento(Ponto a, Ponto b, Ponto p) {
    return lado(a, b, p) == 0 &&
           min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}

string onde(const vector<Ponto>& poligono, Ponto p) {
    int n = poligono.size();
    bool dentro = false;
    for (int i = 0; i < n; i++) {
        Ponto a = poligono[i], b = poligono[(i + 1) % n];
        if (noSegmento(a, b, p)) return "BOUNDARY";
        if (a.y > b.y) swap(a, b);  // a é a ponta de baixo
        // O raio sai de p para a direita. A ponta de baixo conta e a de
        // cima não, para um vértice não ser contado duas vezes.
        if (a.y <= p.y && p.y < b.y && lado(a, b, p) > 0) dentro = !dentro;
    }
    return dentro ? "INSIDE" : "OUTSIDE";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Ponto> poligono(n);
    for (auto& [x, y] : poligono) cin >> x >> y;
    while (m--) {
        Ponto p;
        cin >> p.x >> p.y;
        cout << onde(poligono, p) << '\n';
    }
}
