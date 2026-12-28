#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int x, y, z;  // quantas vezes Alice joga pedra, tesoura e papel
        cin >> x >> y >> z;

        // Bob repete sempre a mesma jogada, então a ordem não importa.
        char jogada;
        if (y >= z) jogada = 'R';       // vence y tesouras, perde z papéis
        else if (z >= x) jogada = 'S';  // vence z papéis, perde x pedras
        else jogada = 'P';              // aqui x > z > y: vence x, perde y

        cout << string(x + y + z, jogada) << '\n';
    }
}
