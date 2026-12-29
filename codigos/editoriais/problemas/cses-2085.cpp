#include <bits/stdc++.h>
using namespace std;

struct Reta {
    long long m, b;  // y = m * x + b
    long long em(long long x) const { return m * x + b; }
};

const int MAXS = 1'000'000;
Reta melhor[4 * MAXS + 4];  // uma reta por nó da árvore

void insere(Reta nova, int no = 1, int l = 1, int r = MAXS) {
    int meio = (l + r) / 2;
    if (nova.em(meio) < melhor[no].em(meio)) swap(nova, melhor[no]);
    if (l == r) return;
    // nova perde no meio: só pode ganhar em um dos lados
    if (nova.em(l) < melhor[no].em(l)) insere(nova, 2 * no, l, meio);
    else if (nova.em(r) < melhor[no].em(r))
        insere(nova, 2 * no + 1, meio + 1, r);
}

long long consulta(int x) {
    long long resp = LLONG_MAX;
    int no = 1, l = 1, r = MAXS;
    while (true) {
        resp = min(resp, melhor[no].em(x));
        if (l == r) return resp;
        int meio = (l + r) / 2;
        if (x <= meio) no = 2 * no, r = meio;
        else no = 2 * no + 1, l = meio + 1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<int> s(n), f(n);
    for (int& v : s) cin >> v;
    for (int& v : f) cin >> v;

    // No começo, toda a árvore guarda a reta da habilidade inicial
    fill(begin(melhor), end(melhor), Reta{x, 0});
    long long t = 0;
    for (int i = 0; i < n; i++) {
        t = consulta(s[i]);     // menor tempo matando o monstro i
        insere({f[i], t});      // próximo monstro: t + f[i] * s
    }
    cout << t << '\n';
}
