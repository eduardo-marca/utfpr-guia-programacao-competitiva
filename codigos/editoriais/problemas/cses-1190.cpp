#include <bits/stdc++.h>
using namespace std;

struct No {
    long long soma = 0;     // soma do trecho inteiro
    long long comeco = 0;   // melhor soma de um começo do trecho
    long long fim = 0;      // melhor soma de um fim do trecho
    long long melhor = 0;   // melhor soma de um pedaço qualquer
};

No folha(long long x) {
    long long p = max(x, 0LL);  // o pedaço vazio vale 0
    return {x, p, p, p};
}

// Junta dois trechos vizinhos: a à esquerda, b à direita.
No junta(const No& a, const No& b) {
    No c;
    c.soma = a.soma + b.soma;
    c.comeco = max(a.comeco, a.soma + b.comeco);
    c.fim = max(b.fim, b.soma + a.fim);
    c.melhor = max({a.melhor, b.melhor, a.fim + b.comeco});
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int folhas = 1;
    while (folhas < n) folhas *= 2;  // mantém os trechos em ordem
    vector<No> arv(2 * folhas);
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        arv[folhas + i] = folha(x);
    }
    for (int v = folhas - 1; v > 0; v--)
        arv[v] = junta(arv[2 * v], arv[2 * v + 1]);

    while (m--) {
        int k;
        long long x;
        cin >> k >> x;
        int v = folhas + k - 1;
        arv[v] = folha(x);
        for (v /= 2; v > 0; v /= 2) arv[v] = junta(arv[2 * v], arv[2 * v + 1]);
        cout << arv[1].melhor << '\n';
    }
}
