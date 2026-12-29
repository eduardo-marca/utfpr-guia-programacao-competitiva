#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const ull MOD = 1000000000, LIMITE = 8 * MOD * MOD;
const int D = 10;  // maior distância de um pulo
int K;             // energia máxima

// Polinômio na energia: p[e] = quantas maneiras gastam exatamente e.
typedef vector<ull> Energia;

// acc += a * b, sem os termos que passam de K. O resto da divisão fica para
// depois: acc é mantido abaixo de LIMITE, e cada produto é menor que MOD^2.
void soma_produto(Energia& acc, const Energia& a, const Energia& b) {
    for (int i = 0; i <= K; i++) {
        if (a[i] == 0) continue;
        for (int j = 0; i + j <= K; j++) {
            ull v = acc[i + j] + a[i] * b[j];
            acc[i + j] = v >= LIMITE ? v - LIMITE : v;
        }
    }
}

void reduz(Energia& p) {
    for (ull& v : p) v %= MOD;
}

vector<Energia> pulo;  // pulo[d][p] = tipos de pulo de distância d e custo p

// r tem coeficientes de x^0 até x^(tam-1). Troca cada x^i, com i >= D, por
// soma de pulo[d] * x^(i-d).
void reduz_grau(vector<Energia>& r) {
    for (int i = (int)r.size() - 1; i >= D; i--) {
        reduz(r[i]);
        for (int d = 1; d <= D; d++) soma_produto(r[i - d], r[i], pulo[d]);
    }
    r.resize(D);
    for (Energia& p : r) reduz(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m >> K;
    pulo.assign(D + 1, Energia(K + 1, 0));
    for (int i = 0; i < m; i++) {
        int d, p;
        cin >> d >> p;
        pulo[d][p]++;
    }

    // maneiras[i]: jeitos de andar i pedras, para i < D, pela recorrência.
    vector<Energia> maneiras(D, Energia(K + 1, 0));
    maneiras[0][0] = 1;
    for (int i = 1; i < D; i++) {
        for (int d = 1; d <= i; d++)
            soma_produto(maneiras[i], maneiras[i - d], pulo[d]);
        reduz(maneiras[i]);
    }

    // Calcula x^(n-1) reduzido, lendo os bits de n - 1 do maior ao menor.
    vector<Energia> r(D, Energia(K + 1, 0));
    r[0][0] = 1;
    for (int bit = 29; bit >= 0; bit--) {
        vector<Energia> q(2 * D, Energia(K + 1, 0));
        int desloca = ((n - 1) >> bit) & 1;  // multiplica também por x
        for (int i = 0; i < D; i++)
            for (int j = 0; j < D; j++)
                soma_produto(q[i + j + desloca], r[i], r[j]);
        reduz_grau(q);
        r = q;
    }

    Energia total(K + 1, 0);
    for (int i = 0; i < D; i++) soma_produto(total, r[i], maneiras[i]);
    ull resposta = 0;
    for (ull v : total) resposta = (resposta + v) % MOD;
    cout << resposta << '\n';
}
