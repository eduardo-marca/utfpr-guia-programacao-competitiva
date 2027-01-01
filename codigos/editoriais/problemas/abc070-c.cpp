#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long resposta = 1;
    for (int i = 0; i < n; i++) {
        long long t;
        cin >> t;
        // Divide antes de multiplicar, para não estourar.
        resposta = resposta / gcd(resposta, t) * t;
    }
    cout << resposta << '\n';
}
