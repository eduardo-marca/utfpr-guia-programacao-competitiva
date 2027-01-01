#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    vector<long long> vezes(1 << 10);
    int mascara = 0;  // bit d ligado: d apareceu um número ímpar de vezes
    vezes[0] = 1;     // prefixo vazio
    long long resposta = 0;
    for (char c : s) {
        mascara ^= 1 << (c - '0');
        resposta += vezes[mascara];
        vezes[mascara]++;
    }
    cout << resposta << '\n';
}
