#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
#define sz(x) (int)(x).size()

// Final 2023 L (Latam++): f[i] = expressões válidas que começam em i, da
// direita para a esquerda. Uma expressão é um termo ou um termo, um operador
// e outra expressão. O(|S|).
int main() {
    string s;
    cin >> s;
    int n = sz(s);
    auto letra = [&](int i) { return 'a' <= s[i] && s[i] <= 'z'; };
    auto oper = [&](int i) {
        return i < n && !letra(i) && s[i] != '(' && s[i] != ')';
    };
    // ruim[i]: quantos vizinhos proibidos há entre as posições 0 e i.
    vi ruim(n, 0), par(n, -1), pilha;
    for (int i = 0; i < n; i++) {
        if (i > 0) {
            // Depois de letra ou ")" vem o fim de um termo ou a letra
            // seguinte; depois de operador ou "(", o começo de um termo.
            bool fim = letra(i - 1) || s[i - 1] == ')';
            bool ok = fim ? oper(i) || s[i] == ')' : letra(i) || s[i] == '(';
            if (letra(i - 1) && letra(i)) ok = true;
            ruim[i] = ruim[i - 1] + !ok;
        }
        if (s[i] == '(') pilha.push_back(i);
        if (s[i] == ')' && !pilha.empty()) {
            par[pilha.back()] = i;
            pilha.pop_back();
        }
    }
    vll f(n + 2, 0);
    vi fim(n + 1, 0);                    // fim da sequência de letras de i
    ll total = 0;
    for (int i = n - 1; i >= 0; i--) {
        int j = -1;                      // onde termina o termo inteiro
        if (letra(i)) {
            fim[i] = j = i + 1 < n && letra(i + 1) ? fim[i + 1] : i;
            f[i] = j - i + 1;            // os pedaços do nome também valem
        } else if (s[i] == '(' && par[i] != -1 && ruim[i] == ruim[par[i]]) {
            j = par[i];
            f[i] = 1;
        }
        if (j != -1 && oper(j + 1)) f[i] += f[j + 2];
        total += f[i];
    }
    cout << total << "\n";
}
