#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long aqui = 0;            // melhor soma que termina na posição atual
    long long melhor = LLONG_MIN;  // melhor soma encontrada até agora
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        aqui = max(aqui, 0LL) + x;  // continua o trecho ou começa em x
        melhor = max(melhor, aqui);
    }
    cout << melhor << '\n';
}
