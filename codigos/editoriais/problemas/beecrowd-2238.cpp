#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    long long melhor = -1;
    auto testa = [&](long long n) {
        bool ok = n % a == 0 && n % b != 0 && d % n != 0;
        if (ok && (melhor == -1 || n < melhor)) melhor = n;
    };
    for (long long i = 1; i * i <= c; i++)  // n é divisor de c
        if (c % i == 0) {
            testa(i);
            testa(c / i);
        }
    cout << melhor << '\n';
}
