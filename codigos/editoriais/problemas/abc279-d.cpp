#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;
    // Tempo total se o poder for usado n vezes.
    auto tempo = [&](long long n) {
        return (long double)b * n + a / sqrtl(n + 1);
    };
    // O tempo desce e depois sobe. Procura o primeiro n em que já não
    // vale a pena usar o poder mais uma vez.
    long long lo = 0, hi = a;
    while (lo < hi) {
        long long meio = (lo + hi) / 2;
        if (tempo(meio) <= tempo(meio + 1)) hi = meio;
        else lo = meio + 1;
    }
    cout << fixed << setprecision(10) << tempo(lo) << '\n';
}
