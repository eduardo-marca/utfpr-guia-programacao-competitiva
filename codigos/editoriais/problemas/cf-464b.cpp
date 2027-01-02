#include <bits/stdc++.h>
using namespace std;

array<long long, 3> p[8];

long long quadrado(int i, int j) {  // distância ao quadrado
    long long soma = 0;
    for (int k = 0; k < 3; k++) {
        long long d = p[i][k] - p[j][k];
        soma += d * d;
    }
    return soma;
}

bool cubo() {
    long long lado = LLONG_MAX;  // lado ao quadrado
    for (int j = 1; j < 8; j++) lado = min(lado, quadrado(0, j));
    if (lado == 0) return false;
    for (int i = 0; i < 8; i++) {
        int arestas = 0, faces = 0, internas = 0;
        for (int j = 0; j < 8; j++) {
            if (i == j) continue;
            long long d = quadrado(i, j);
            arestas += d == lado;
            faces += d == 2 * lado;
            internas += d == 3 * lado;
        }
        if (arestas != 3 || faces != 3 || internas != 1) return false;
    }
    return true;
}

// Escolhe a ordem dos números das linhas i, i + 1, ..., 7.
bool tenta(int i) {
    if (i == 8) return cubo();
    sort(p[i].begin(), p[i].end());
    do {
        if (tenta(i + 1)) return true;
    } while (next_permutation(p[i].begin(), p[i].end()));
    return false;
}

int main() {
    for (auto& linha : p) cin >> linha[0] >> linha[1] >> linha[2];
    if (!tenta(1)) {  // a linha 0 pode ficar como está
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    for (auto& linha : p) {
        cout << linha[0] << ' ' << linha[1] << ' ' << linha[2] << '\n';
    }
}
