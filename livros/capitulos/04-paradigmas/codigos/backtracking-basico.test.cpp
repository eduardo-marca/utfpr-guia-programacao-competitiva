#include "backtracking-basico.cpp"

int main() {
    for (int n = 1; n <= 7; n++) {
        vector<string> res, bruta;
        string s;
        parenteses(n, 0, 0, s, res);
        for (int m = 0; m < (1 << (2 * n)); m++) {  // todas as strings
            string t;
            int saldo = 0;
            bool ok = true;
            for (int i = 2 * n - 1; i >= 0; i--) {
                t += (m >> i & 1) ? ')' : '(';
                saldo += (m >> i & 1) ? -1 : 1;
                if (saldo < 0) ok = false;
            }
            if (ok && saldo == 0) bruta.push_back(t);
        }
        assert(res == bruta);
        if (n == 3) assert(sz(res) == 5 && res[1] == "(()())");
    }
    for (int n = 0; n <= 8; n++)
        for (int k = 0; k <= n; k++) {
            vector<vi> res, bruta;
            vi atual;
            combinacoes(1, n, k, atual, res);
            for (int m = 0; m < (1 << n); m++) {
                vi v;
                for (int i = 0; i < n; i++)
                    if (m >> i & 1) v.push_back(i + 1);
                if (sz(v) == k) bruta.push_back(v);
            }
            sort(all(bruta));
            assert(res == bruta);
        }
}
