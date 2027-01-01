#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    int resposta = 100;  // maior que qualquer contagem possível
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        int vezes = 0;  // quantas vezes x pode ser dividido por 2
        while (x % 2 == 0) {
            x /= 2;
            vezes++;
        }
        resposta = min(resposta, vezes);
    }
    cout << resposta << '\n';
}
