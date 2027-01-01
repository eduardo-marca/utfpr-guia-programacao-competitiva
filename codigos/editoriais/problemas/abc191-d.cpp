#include <bits/stdc++.h>
using namespace std;

const long long E = 10000;  // tudo é guardado em décimos de milésimo

long long ler() {
    double v;
    cin >> v;
    return llround(v * E);
}

// Maior inteiro com quadrado até v.
long long raiz(long long v) {
    long long s = sqrtl(v);
    while (s * s > v) s--;
    while ((s + 1) * (s + 1) <= v) s++;
    return s;
}

// Divisão por E arredondada para baixo, também para negativos.
long long piso(long long a) { return a >= 0 ? a / E : -((-a + E - 1) / E); }

int main() {
    long long x = ler(), y = ler(), r = ler();
    long long total = 0;
    for (long long i = piso(x - r); i * E <= x + r; i++) {
        long long dx = i * E - x;
        if (abs(dx) > r) continue;
        long long s = raiz(r * r - dx * dx);
        // Múltiplos de E no intervalo [y - s, y + s].
        total += piso(y + s) - piso(y - s - 1);
    }
    cout << total << '\n';
}
