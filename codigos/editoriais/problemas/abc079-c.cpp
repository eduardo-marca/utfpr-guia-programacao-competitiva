#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    // Cada bit de sinais escolhe uma operação: 1 soma, 0 subtrai.
    for (int sinais = 0; sinais < 8; sinais++) {
        int total = s[0] - '0';
        string conta(1, s[0]);
        for (int i = 0; i < 3; i++) {
            int digito = s[i + 1] - '0';
            if (sinais >> i & 1) {
                total += digito;
                conta += '+';
            } else {
                total -= digito;
                conta += '-';
            }
            conta += s[i + 1];
        }
        if (total == 7) {
            cout << conta << "=7\n";
            return 0;
        }
    }
}
