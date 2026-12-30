#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

// Final 2026 K (Kayaking): DP por colunas. Cada célula recebe direção e um
// palpite, segura ou não, e a coluna seguinte confere os palpites. Só os
// ciclos marcados como seguros precisam ser proibidos. O(N^2).
const int MOD = 998244353;

int main() {
    int n;
    cin >> n;
    vector<string> g(4);
    for (auto& l : g) cin >> l;
    const string DIR = "<>^v";
    // Estado depois de uma coluna: para cada linha, seg[l] (a célula é
    // segura) e dir[l] (ela aponta para a direita), mais laco: há um ciclo
    // aberto, que ainda pode se fechar.
    //   bits: seg[0], seg[1], dir[0], dir[1], laco
    // A margem esquerda vira uma coluna que não aponta para a direita.
    vector<vi> dp(32);
    int s0 = (g[1][0] == '.') | (g[2][0] == '.') << 1;
    dp[s0] = {1};
    for (int j = 1; j <= n; j++) {
        vector<vi> nova(32, vi(2 * j + 1, 0));
        for (int e = 0; e < 32; e++) {
            if (dp[e].empty()) continue;
            // passa[f]: quantas escolhas de direção levam do estado e ao f.
            array<int, 32> passa{};
            for (int op = 0; op < 64; op++) {
                char d[2] = {DIR[op & 3], DIR[op >> 2 & 3]};
                int seg[2] = {op >> 4 & 1, op >> 5 & 1};
                bool ok = true;
                for (int l = 0; l < 2; l++) {
                    int antes = e >> l & 1, veio = e >> (2 + l) & 1;
                    if (g[l + 1][j] != '?' && g[l + 1][j] != d[l]) ok = false;
                    // Quem aponta para esta célula tem o mesmo destino.
                    if (veio && antes != seg[l]) ok = false;
                    if (d[l] == '<') {
                        if (antes != seg[l]) ok = false;
                        if (veio && seg[l]) ok = false;       // ciclo "><"
                    }
                    char sai = l == 0 ? '^' : 'v';            // para a borda
                    if (d[l] == sai && seg[l] != (g[3 * l][j] == '.'))
                        ok = false;
                    if (d[l] == (l == 0 ? 'v' : '^') && seg[0] != seg[1])
                        ok = false;
                }
                if (d[0] == 'v' && d[1] == '^' && seg[0]) ok = false;
                // Ciclo maior: vai por uma linha e volta pela outra.
                int laco = 0;
                for (int l = 0; l < 2; l++) {
                    char sobe = l == 0 ? '^' : 'v';   // da outra linha para l
                    char desce = l == 0 ? 'v' : '^';
                    bool aberto = (e >> 4 & 1) && (e >> (2 + l) & 1);
                    if (d[l] == '>' && d[1 - l] == sobe && seg[l]) laco = 1;
                    if (aberto && d[1 - l] == '<') {
                        if (d[l] == '>') laco = 1;
                        if (d[l] == desce) ok = false;
                    }
                }
                int f = seg[0] | seg[1] << 1 | (d[0] == '>') << 2 |
                        (d[1] == '>') << 3 | laco << 4;
                if (ok) passa[f]++;
            }
            for (int f = 0; f < 32; f++) {
                if (!passa[f]) continue;
                int k = (f & 1) + (f >> 1 & 1);
                for (int i = 0; i < sz(dp[e]); i++)
                    nova[f][i + k] =
                        (nova[f][i + k] + (ll)passa[f] * dp[e][i]) % MOD;
            }
        }
        for (int f = 0; f < 32; f++)            // descarta os estados vazios
            if (count(all(nova[f]), 0) == sz(nova[f])) nova[f].clear();
        swap(dp, nova);
    }
    vll resp(2 * n + 1, 0);
    for (int e = 0; e < 32; e++) {
        bool ok = true;
        for (int l = 0; l < 2; l++)             // quem sai pela direita
            if (e >> (2 + l) & 1 && (e >> l & 1) != (g[l + 1][n + 1] == '.'))
                ok = false;
        if (ok)
            for (int i = 0; i < sz(dp[e]); i++) resp[i] += dp[e][i];
    }
    for (int i = 0; i <= 2 * n; i++)
        cout << resp[i] % MOD << " \n"[i == 2 * n];
}
