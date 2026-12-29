#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, total = 0;
    cin >> n;
    long long quantos = n + 1;  // números de 0 até n
    // metade = 2^b: tamanho de cada trecho de zeros e de uns no bit b
    for (long long metade = 1; metade <= n; metade *= 2) {
        long long bloco = 2 * metade;
        total += quantos / bloco * metade;            // blocos completos
        total += max(0LL, quantos % bloco - metade);  // uns do que sobra
    }
    cout << total << '\n';
}
