#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, x;
    cin >> a >> b >> x;
    auto cabe = [&](long long n) {
        long long algarismos = to_string(n).size();
        return a * n + b * algarismos <= x;
    };
    // bom cabe no dinheiro (0 quer dizer "não comprar"); ruim não serve.
    long long bom = 0, ruim = 1000000001;
    while (ruim - bom > 1) {
        long long meio = (bom + ruim) / 2;
        if (cabe(meio)) bom = meio;
        else ruim = meio;
    }
    cout << bom << '\n';
}
