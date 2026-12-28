#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long INF = LLONG_MAX / 2;
    int n;
    cin >> n;

    // custo[v]: menor energia gasta para ter exatamente v vitórias.
    // Com v vitórias, o nível é v + 1.
    vector<long long> custo(n + 1, INF);
    custo[0] = 0;
    for (int i = 0; i < n; i++) {
        long long nivel, forca;
        cin >> nivel >> forca;
        if (i == n - 1) {  // o último monstro tem de ser derrotado
            long long melhor = INF;
            for (int v = 0; v <= i; v++)
                if (v + 1 >= nivel) melhor = min(melhor, custo[v]);
            cout << (melhor == INF ? -1 : melhor + forca) << '\n';
            break;
        }

        // De trás para a frente: custo[v] ainda é o valor de antes do
        // monstro i, então ele não é derrotado duas vezes.
        for (int v = i; v >= 0 && v + 1 >= nivel; v--)
            if (custo[v] < INF)
                custo[v + 1] = min(custo[v + 1], custo[v] + forca);
    }
}
