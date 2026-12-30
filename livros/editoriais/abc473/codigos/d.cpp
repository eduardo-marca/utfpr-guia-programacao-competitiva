#include <bits/stdc++.h>
using namespace std;

// Escolhe a[i], a[i+1], ..., a[n], sabendo que ainda faltam "resta"
// unidades na soma. Testa os valores em ordem crescente.
void completa(int i, int resta, int n, vector<int>& a, string& saida) {
    if (i == n) {
        // O último valor é forçado: n * a[n] = resta.
        if (resta % n != 0) return;
        a[n] = resta / n;
        for (int j = 1; j <= n; j++) {
            saida += to_string(a[j]);
            saida += j < n ? ' ' : '\n';
        }
        return;
    }
    for (a[i] = 0; i * a[i] <= resta; a[i]++)
        completa(i + 1, resta - i * a[i], n, a, saida);
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);  // usamos os índices de 1 a n
    string saida;          // junta tudo para imprimir de uma vez
    completa(1, k, n, a, saida);
    cout << saida;
}
