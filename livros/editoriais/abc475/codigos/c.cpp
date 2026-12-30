#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, s;
    long long limite;
    cin >> n >> s >> limite;
    vector<long long> pos(n + 1);  // pos[i]: distância da cidade 1 à i
    for (int i = 2; i <= n; i++) {
        long long a;
        cin >> a;
        pos[i] = pos[i - 1] + a;
    }

    // As cidades visitadas formam um intervalo [e, d] que contém s.
    int melhor = 1;
    for (int e = 1; e <= s; e++)
        for (int d = s; d <= n; d++) {
            long long esq = pos[s] - pos[e], dir = pos[d] - pos[s];
            // O lado visitado primeiro é percorrido duas vezes.
            if (esq + dir + min(esq, dir) <= limite)
                melhor = max(melhor, d - e + 1);
        }
    cout << melhor << '\n';
}
