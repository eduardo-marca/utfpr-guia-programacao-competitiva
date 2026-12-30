#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    // Pontos em que a inclinação de f muda: à esquerda do mínimo (o maior
    // em cima) e à direita (o menor em cima). O valor real de um ponto é o
    // guardado menos t, à esquerda, e mais t, à direita.
    priority_queue<long long> esq;
    priority_queue<long long, vector<long long>, greater<long long>> dir;
    // No instante 0, só a posição 0 é possível: paredes de n + 1 pontos.
    for (int i = 0; i <= n; i++) {
        esq.push(0);
        dir.push(0);
    }

    long long minimo = 0;
    while (n--) {
        long long t, d, x;
        cin >> t >> d >> x;
        if (d == 0) {  // soma max(0, x - p)
            minimo += max(0LL, x - (dir.top() + t));
            dir.push(x - t);
            esq.push(dir.top() + t + t);
            dir.pop();
        } else {  // soma max(0, p - x)
            minimo += max(0LL, (esq.top() - t) - x);
            esq.push(x + t);
            dir.push(esq.top() - t - t);
            esq.pop();
        }
    }
    cout << minimo << '\n';
}
