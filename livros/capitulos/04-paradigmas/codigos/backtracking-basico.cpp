// Dois primeiros exemplos de backtracking, com o mesmo formato:
// escolhe, chama a recursão e desfaz a escolha.

// (1) Todas as sequências balanceadas com n pares de parênteses, em ordem
//     alfabética. Uso: string s; parenteses(n, 0, 0, s, res);
//     ab e fe: quantos '(' e ')' já foram escritos.
void parenteses(int n, int ab, int fe, string& s, vector<string>& res) {
    if (sz(s) == 2 * n) {
        res.push_back(s);
        return;
    }
    if (ab < n) {                    // ainda há '(' para usar
        s.push_back('(');
        parenteses(n, ab + 1, fe, s, res);
        s.pop_back();                // desfaz
    }
    if (fe < ab) {                   // há um '(' aberto para fechar
        s.push_back(')');
        parenteses(n, ab, fe + 1, s, res);
        s.pop_back();                // desfaz
    }
}

// (2) Todas as escolhas de k números de ini..n, em ordem crescente.
//     Uso: vi atual; combinacoes(1, n, k, atual, res);
//     Para permitir repetição (sequências não decrescentes), chame a
//     recursão com x em vez de x + 1 e faça o laço ir até n.
void combinacoes(int ini, int n, int k, vi& atual, vector<vi>& res) {
    if (sz(atual) == k) {
        res.push_back(atual);
        return;
    }
    int faltam = k - sz(atual);
    for (int x = ini; x <= n - faltam + 1; x++) {  // poda: sobra o bastante
        atual.push_back(x);
        combinacoes(x + 1, n, k, atual, res);
        atual.pop_back();            // desfaz
    }
}
