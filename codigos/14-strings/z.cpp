// Função Z: z[i] = tamanho do maior prefixo comum entre s e s[i..].
// Convenção: z[0] = 0. O(n).
vi funcao_z(const string& s) {
    int n = sz(s);
    vi z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; i++) {  // [l, r): Z-box mais à direita
        if (i < r) z[i] = min(r - i, z[i - l]);  // reaproveita o já comparado
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

// Ocorrências de p em t com a função Z de p + '#' + t, onde '#' não
// aparece em nenhuma das duas. O(|p| + |t|).
vi busca_z(const string& p, const string& t) {
    vi z = funcao_z(p + '#' + t), occ;
    for (int i = 0; i < sz(t); i++)
        if (z[sz(p) + 1 + i] >= sz(p)) occ.push_back(i);
    return occ;
}
