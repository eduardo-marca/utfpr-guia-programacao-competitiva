#include <bits/stdc++.h>
using namespace std;

// Quantos números de 0 a n não têm dígitos vizinhos iguais.
long long conta(long long n) {
    if (n < 0) return 0;
    if (n == 0) return 1;
    string s = to_string(n);
    int tam = s.size();
    vector<long long> pot(tam + 1, 1);  // potências de 9
    for (int i = 1; i <= tam; i++) pot[i] = pot[i - 1] * 9;

    long long total = 1;                           // o número 0
    for (int k = 1; k < tam; k++) total += pot[k];  // menos dígitos que n

    int anterior = -1;
    for (int i = 0; i < tam; i++) {
        int limite = s[i] - '0';
        // Os dígitos antes de i são iguais aos de n; este é menor.
        for (int d = (i == 0 ? 1 : 0); d < limite; d++)
            if (d != anterior) total += pot[tam - 1 - i];
        if (limite == anterior) return total;  // n repete um dígito aqui
        anterior = limite;
    }
    return total + 1;  // o próprio n
}

int main() {
    long long a, b;
    cin >> a >> b;
    cout << conta(b) - conta(a - 1) << '\n';
}
