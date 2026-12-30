// Função de prefixo (KMP). pi[i] = tamanho da maior borda própria de
// s[0..i] (maior prefixo que também é sufixo, sem ser a string toda).
// O(n).
vi prefixo(const string& s) {
    int n = sz(s);
    vi pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];                  // tenta estender a borda anterior
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];  // próxima borda menor
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    return pi;
}

// Posições (início) de todas as ocorrências de p em t. O(|p| + |t|).
vi kmp(const string& p, const string& t) {
    vi pi = prefixo(p), occ;
    int m = sz(p), k = 0;                   // k = caracteres de p casados
    if (m == 0) return occ;
    for (int i = 0; i < sz(t); i++) {
        while (k > 0 && (k == m || t[i] != p[k])) k = pi[k - 1];
        if (t[i] == p[k]) k++;
        if (k == m) occ.push_back(i - m + 1);
    }
    return occ;
}

// Menor período de s: menor d > 0 com s[i] = s[i + d] para todo i.
// Se d divide |s|, s é a repetição de s[0..d).
int periodo(const string& s) {
    if (s.empty()) return 0;
    return sz(s) - prefixo(s).back();
}
