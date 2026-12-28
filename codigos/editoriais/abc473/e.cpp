#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    // Restos das somas de prefixo desde o último corte, inclusive ele.
    set<int> vistos = {0};
    int resto = 0, resposta = 0;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        resto = (resto + a) % k;
        if (vistos.count(resto)) {
            // Um trecho divisível por k termina aqui: corta já.
            resposta++;
            vistos.clear();
        }
        vistos.insert(resto);
    }
    cout << resposta << '\n';
}
