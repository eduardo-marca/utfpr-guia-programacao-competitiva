#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, m, a;
    cin >> n >> m >> a;
    long long colunas = (n + a - 1) / a;  // n / a, arredondado para cima
    long long linhas = (m + a - 1) / a;
    cout << colunas * linhas << '\n';
}
