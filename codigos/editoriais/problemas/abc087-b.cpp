#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, c, x;
    cin >> a >> b >> c >> x;
    int maneiras = 0;
    for (int i = 0; i <= a; i++) {      // moedas de 500
        for (int j = 0; j <= b; j++) {  // moedas de 100
            int falta = x - 500 * i - 100 * j;
            // O resto precisa sair só de moedas de 50.
            if (falta >= 0 && falta / 50 <= c) maneiras++;
        }
    }
    cout << maneiras << '\n';
}
