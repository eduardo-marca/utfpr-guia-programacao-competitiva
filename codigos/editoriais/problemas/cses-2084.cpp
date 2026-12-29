#include <bits/stdc++.h>
using namespace std;

struct Reta {
    long long m, b;  // y = m * x + b
    long long em(long long x) const { return m * x + b; }
};

// Com inclinações a.m > b.m > c.m, diz se b nunca é a única menor.
bool inutil(Reta a, Reta b, Reta c) {
    return (c.b - a.b) * (a.m - b.m) <= (b.b - a.b) * (a.m - c.m);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> s(n), f(n);
    for (long long& v : s) cin >> v;
    for (long long& v : f) cin >> v;

    // Cada monstro morto (e o começo do jogo) vira uma reta: a inclinação é
    // a habilidade a partir dali, e o termo b é o tempo já gasto.
    deque<Reta> retas = {{x, 0}};
    long long tempo = 0;
    for (int i = 0; i < n; i++) {
        // As forças só crescem: a reta da frente, quando perde, perde para
        // sempre.
        while (retas.size() >= 2 && retas[1].em(s[i]) <= retas[0].em(s[i]))
            retas.pop_front();
        tempo = retas[0].em(s[i]);  // menor tempo para matar o monstro i

        Reta nova = {f[i], tempo};
        if (retas.back().m == nova.m) {  // paralelas: fica só a mais baixa
            if (retas.back().b <= nova.b) continue;
            retas.pop_back();
        }
        while (retas.size() >= 2 &&
               inutil(retas[retas.size() - 2], retas.back(), nova))
            retas.pop_back();
        retas.push_back(nova);
    }
    cout << tempo << '\n';
}
