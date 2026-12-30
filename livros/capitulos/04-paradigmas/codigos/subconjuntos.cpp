// Geração de todos os subconjuntos e de todas as permutações de {0..n-1}.
// Subconjuntos: O(2^n * n). Permutações: O(n! * n).

// (1) Subconjuntos por máscara de bits (iterativo).
vector<vi> subconjuntos_mascara(int n) {
    vector<vi> res;
    for (int m = 0; m < (1 << n); m++) {
        vi s;
        for (int i = 0; i < n; i++)
            if (m >> i & 1) s.push_back(i);
        res.push_back(s);
    }
    return res;
}

// (2) Subconjuntos por recursão: para cada elemento, inclui ou não inclui.
void subconjuntos_rec(int i, int n, vi& atual, vector<vi>& res) {
    if (i == n) {
        res.push_back(atual);
        return;
    }
    subconjuntos_rec(i + 1, n, atual, res);   // sem o elemento i
    atual.push_back(i);
    subconjuntos_rec(i + 1, n, atual, res);   // com o elemento i
    atual.pop_back();                         // desfaz a escolha
}

// (3) Permutações por recursão: escolhe o próximo entre os não usados.
void permutacoes_rec(int n, vi& atual, vector<bool>& usado,
                     vector<vi>& res) {
    if (sz(atual) == n) {
        res.push_back(atual);
        return;
    }
    for (int x = 0; x < n; x++) {
        if (usado[x]) continue;
        usado[x] = true, atual.push_back(x);
        permutacoes_rec(n, atual, usado, res);
        usado[x] = false, atual.pop_back();   // desfaz a escolha
    }
}
