#include <bits/stdc++.h>
using namespace std;

const int MAX = 676;
int n;
bitset<MAX> alcanca[MAX];  // de um nome, a quais outros se chega
vector<int> grupos;        // um nome de cada ciclo ou nome solto
vector<int> par;
vector<bool> visto;

bool tenta(int u) {
    for (int v : grupos) {
        if (v == u || !alcanca[u][v] || visto[v]) continue;
        visto[v] = true;
        if (par[v] == -1 || tenta(par[v])) {
            par[v] = u;
            return true;
        }
    }
    return false;
}

int main() {
    cin >> n;
    vector<string> s(n);
    for (string& x : s) cin >> x;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (s[i][1] == s[j][0]) alcanca[i][j] = true;
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (alcanca[i][k]) alcanca[i] |= alcanca[k];
        }
    }
    // Nomes que se alcançam nos dois sentidos viram um só.
    for (int i = 0; i < n; i++) {
        bool novo = true;
        for (int g : grupos) {
            if (alcanca[i][g] && alcanca[g][i]) novo = false;
        }
        if (novo) grupos.push_back(i);
    }
    par.assign(n, -1);
    int pares = 0;
    for (int g : grupos) {
        visto.assign(n, false);
        if (tenta(g)) pares++;
    }
    cout << grupos.size() - pares << '\n';
}
