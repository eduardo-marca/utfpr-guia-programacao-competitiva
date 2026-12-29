#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    long long x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;

    // Fila com as posições e os valores que ainda podem ser mínimo.
    // Os valores crescem do começo (ini) até o fim (fim - 1).
    vector<int> pos(n), valor(n);
    int ini = 0, fim = 0;
    int resposta = 0;
    for (int i = 0; i < n; i++) {
        int v = x;
        while (fim > ini && valor[fim - 1] >= v) fim--;  // v é melhor
        pos[fim] = i;
        valor[fim] = v;
        fim++;
        if (pos[ini] <= i - k) ini++;         // saiu da janela
        if (i >= k - 1) resposta ^= valor[ini];  // janela completa
        x = (a * x + b) % c;                  // próximo elemento
    }
    cout << resposta << '\n';
}
