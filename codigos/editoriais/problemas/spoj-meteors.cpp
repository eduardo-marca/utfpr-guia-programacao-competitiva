#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int lerInt() {  // leitura rápida: são mais de um milhão de números
    int c = getchar_unlocked(), x = 0;
    while (c < '0') c = getchar_unlocked();
    while (c >= '0') {
        x = 10 * x + (c - '0');
        c = getchar_unlocked();
    }
    return x;
}

int main() {
    int n = lerInt(), m = lerInt();
    // setores do país i: posições ini[i] até ini[i + 1] - 1 de "setor"
    vector<int> dono(m + 1), ini(n + 2, 0), setor(m);
    for (int s = 1; s <= m; s++) {
        dono[s] = lerInt() - 1;
        ini[dono[s] + 2]++;
    }
    for (int i = 2; i <= n + 1; i++) ini[i] += ini[i - 1];
    for (int s = 1; s <= m; s++) setor[ini[dono[s] + 1]++] = s;

    vector<int> meta(n);
    for (int& p : meta) p = lerInt();
    int k = lerInt();
    vector<array<int, 3>> chuva(k);
    for (auto& [l, r, a] : chuva) l = lerInt(), r = lerInt(), a = lerInt();

    int tam = 1;
    while (tam < m + 2) tam *= 2;  // com potência de 2, todo caminho passa
    vector<ll> bit(tam + 1);       // pela posição tam
    ll todos = 0;  // amostras que caíram em todos os setores
    auto somar = [&](int l, int r, ll v) {  // soma v nos setores l a r
        int i = l, j = r + 1;
        // +v a partir de i e -v a partir de j: param quando se encontram
        while (i != j) {
            if (i < j) {
                bit[i] += v;
                i += i & -i;
            } else {
                bit[j] -= v;
                j += j & -j;
            }
        }
    };
    auto valor = [&](int i) {  // amostras do setor i
        ll s = todos;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    };

    // A resposta do país está em (baixo, alto]; alto = k + 1 é "NIE".
    vector<int> baixo(n, 0), alto(n, k + 1);
    while (true) {
        // lista de países que querem ser testados depois da chuva "meio"
        vector<int> primeiro(k + 1, -1), proximo(n, -1);
        bool falta = false;
        for (int i = 0; i < n; i++) {
            if (alto[i] - baixo[i] <= 1) continue;
            int meio = (baixo[i] + alto[i]) / 2;
            proximo[i] = primeiro[meio];
            primeiro[meio] = i;
            falta = true;
        }
        if (!falta) break;

        fill(bit.begin(), bit.end(), 0);
        todos = 0;
        for (int c = 1; c <= k; c++) {
            auto [l, r, a] = chuva[c - 1];
            if (l <= r) {
                somar(l, r, a);
            } else {  // dá a volta: todos os setores, menos r+1 a l-1
                todos += a;
                somar(r + 1, l - 1, -a);
            }
            for (int i = primeiro[c]; i != -1; i = proximo[i]) {
                ll total = 0;
                for (int j = ini[i]; j < ini[i + 1]; j++) {
                    total += valor(setor[j]);
                    if (total >= meta[i]) break;  // também evita estouro
                }
                if (total >= meta[i]) alto[i] = c;
                else baixo[i] = c;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (alto[i] == k + 1) puts("NIE");
        else printf("%d\n", alto[i]);
    }
}
