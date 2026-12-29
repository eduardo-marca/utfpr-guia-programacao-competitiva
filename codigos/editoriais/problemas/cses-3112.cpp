#include <bits/stdc++.h>
using namespace std;

int main() {
    int lo = 1, hi = 1'000'000'000;  // x está em [lo, hi]
    while (lo < hi) {
        int meio = lo + (hi - lo) / 2;
        cout << "? " << meio << endl;  // endl envia a pergunta na hora
        string resposta;
        cin >> resposta;
        if (resposta == "YES") lo = meio + 1;  // meio < x
        else hi = meio;                        // x <= meio
    }
    cout << "! " << lo << endl;
}
