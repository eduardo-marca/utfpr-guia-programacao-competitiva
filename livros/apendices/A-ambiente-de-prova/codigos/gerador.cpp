// Gerador de testes aleatórios para stress testing.
// Uso: ./gerador <semente>  (a mesma semente gera sempre o mesmo teste)
// Adapte o main() ao formato de entrada do problema.
#include <bits/stdc++.h>
using namespace std;

mt19937 rng;

// Inteiro aleatório uniforme no intervalo [l, r]
long long rnd(long long l, long long r) {
    return uniform_int_distribution<long long>(l, r)(rng);
}

int main(int argc, char* argv[]) {
    rng.seed(argc > 1 ? atoi(argv[1]) : 0);
    // Exemplo: um vetor com n em [1, 10] e valores em [-10, 10].
    // Testes PEQUENOS encontram erros rápido e são fáceis de depurar.
    int n = rnd(1, 10);
    cout << n << '\n';
    for (int i = 0; i < n; i++) cout << rnd(-10, 10) << " \n"[i == n - 1];
}
