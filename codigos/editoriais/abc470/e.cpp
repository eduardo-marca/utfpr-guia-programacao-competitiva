#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, vidas;
    cin >> n >> vidas;
    double soma = 0;
    for (int i = 0; i < n; i++) {
        double a;
        cin >> a;
        soma += a;
    }

    // f[k][m]: número esperado de pares que ainda serão retirados, com
    //   k = pares em que nenhuma carta foi vista,
    //   m = pares em que exatamente uma carta foi vista.
    // "ant" é a mesma tabela com uma vida a menos (com 0 vidas, tudo é 0).
    vector<vector<double>> ant(n + 1, vector<double>(n + 1, 0.0));
    for (int v = 1; v <= vidas; v++) {
        vector<vector<double>> f(n + 1, vector<double>(n + 1, 0.0));
        for (int k = 0; k <= n; k++) {
            for (int m = 0; k + m <= n; m++) {
                if (k + m == 0) continue;
                double ocultas = 2 * k + m;  // cartas nunca vistas
                double res = 0;

                // A primeira carta completa um par já visto pela metade.
                if (m > 0) res += m / ocultas * (1 + f[k][m - 1]);

                // A primeira carta é de um par novo: abre outra oculta.
                if (k > 0) {
                    double resto = ocultas - 1;
                    // É a outra carta do mesmo par.
                    double novo = 1 / resto * (1 + f[k - 1][m]);
                    // É a companheira de uma carta conhecida: perde uma
                    // vida e, se sobrar alguma, retira esse par depois.
                    if (m > 0 && v > 1)
                        novo += m / resto * (1 + ant[k - 1][m]);
                    // É de um segundo par novo.
                    if (k > 1)
                        novo += 2 * (k - 1) / resto * ant[k - 2][m + 2];
                    res += 2 * k / ocultas * novo;
                }
                f[k][m] = res;
            }
        }
        ant = f;
    }
    // Todos os pares têm a mesma chance de sair: cada um vale a média.
    cout << fixed << setprecision(10) << ant[n][0] * soma / n << '\n';
}
