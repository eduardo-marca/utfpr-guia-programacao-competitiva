#include <bits/stdc++.h>
using namespace std;

// Respostas dos READ de s, quando a outra thread executa t.
vector<long long> respostas(const string& s, const string& t) {
    int n = s.size(), m = t.size();

    // Posições (a partir de 1) dos WRITE de t. quantos[d]: pares de WRITE
    // consecutivos a distância d.
    vector<int> quantos(m + 1);
    int ultimo_t = 0;
    for (int b = 1; b <= m; b++) {
        if (t[b - 1] != 'W') continue;
        if (ultimo_t > 0) quantos[b - ultimo_t]++;
        ultimo_t = b;
    }

    vector<long long> res;
    int a = 0;               // último WRITE de s antes de i (0: nenhum)
    long long soma = 0;      // soma de min(d, i) sobre os pares
    int maiores = 0;         // pares com distância d >= i
    for (int d = 1; d <= m; d++) maiores += quantos[d];

    for (int i = 1; i <= n; i++) {
        // Ao passar de i-1 para i, min(d, i) cresce 1 se d >= i.
        soma += maiores;
        if (i <= m) maiores -= quantos[i];

        if (s[i - 1] == 'W') {
            a = i;
        } else if (a > 0) {
            // [a, a+m] e, se passar dali, até ultimo_t + i - 1.
            long long fim = a + m;
            if (ultimo_t > 0) fim = max<long long>(fim, ultimo_t + i - 1);
            res.push_back(fim - a + 1);
        } else {
            // O zero inicial e a união das janelas [b, b+i-1].
            res.push_back(1 + (ultimo_t > 0 ? soma + i : 0));
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int casos;
    cin >> casos;
    while (casos--) {
        int n, m;
        string s, t;
        cin >> n >> m >> s >> t;
        for (const auto& res : {respostas(s, t), respostas(t, s)}) {
            for (long long v : res) cout << v << ' ';
            cout << '\n';
        }
    }
}
