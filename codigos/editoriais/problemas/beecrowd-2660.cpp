#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, limite;
    cin >> n >> limite;
    long long atual = 1;  // MMC dos ciclos dados
    for (int i = 0; i < n; i++) {
        long long c;
        cin >> c;
        atual = atual / __gcd(atual, c) * c;
    }

    long long melhor = 0, resposta = 0;
    for (long long x = 1; x <= limite; x++) {
        long long t = atual / __gcd(atual, x) * x;  // novo encontro
        if (t <= limite && t > melhor) {  // só ">": no empate fica o menor x
            melhor = t;
            resposta = x;
        }
    }
    cout << resposta << '\n';
}
