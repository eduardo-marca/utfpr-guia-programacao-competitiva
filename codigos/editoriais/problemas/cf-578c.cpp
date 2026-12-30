#include <bits/stdc++.h>
using namespace std;

vector<double> a;

// Maior soma, em módulo, de um trecho de a_1 - x, ..., a_n - x.
double fraqueza(double x) {
    double maior = 0, menor = 0;  // melhores trechos que terminam aqui
    double resposta = 0;
    for (double v : a) {
        maior = max(maior, 0.0) + v - x;
        menor = min(menor, 0.0) + v - x;
        resposta = max({resposta, maior, -menor});
    }
    return resposta;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    a.resize(n);
    for (double& v : a) cin >> v;

    double l = -10000, r = 10000;
    for (int passo = 0; passo < 100; passo++) {
        double m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
        if (fraqueza(m1) < fraqueza(m2)) r = m2;
        else l = m1;
    }
    cout << fixed << setprecision(9) << fraqueza(l) << '\n';
}
