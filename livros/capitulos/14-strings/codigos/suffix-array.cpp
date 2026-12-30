// Suffix array por duplicação de prefixos com ordenação por contagem:
// sa[i] = início do i-ésimo menor sufixo. O(n log n).
// lcp[i] = maior prefixo comum entre os sufixos sa[i] e sa[i+1] (Kasai,
// O(n)); lcp tem n - 1 posições.
vi suffix_array(string s) {
    s += '\0';                                  // sentinela, menor que tudo
    int n = sz(s), classes = 256;
    vi sa(n), c(n), cnt(max(classes, n), 0), sa2(n), c2(n);
    for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
    for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--cnt[(unsigned char)s[i]]] = i;
    for (int i = 0; i < n; i++) c[i] = (unsigned char)s[i];
    for (int k = 1; k < n; k *= 2) {            // ordena por 2k caracteres
        // deslocando k, os pares já ficam ordenados pela 2ª metade
        for (int i = 0; i < n; i++) sa2[i] = (sa[i] - k + n) % n;
        fill(cnt.begin(), cnt.begin() + classes, 0);   // estável pela 1ª
        for (int i = 0; i < n; i++) cnt[c[i]]++;
        for (int i = 1; i < classes; i++) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--cnt[c[sa2[i]]]] = sa2[i];
        c2[sa[0]] = 0, classes = 1;
        for (int i = 1; i < n; i++) {
            pii a = {c[sa[i]], c[(sa[i] + k) % n]};
            pii b = {c[sa[i - 1]], c[(sa[i - 1] + k) % n]};
            c2[sa[i]] = a == b ? classes - 1 : classes++;
        }
        swap(c, c2);
        if (classes == n) break;                // todas distintas
    }
    sa.erase(sa.begin());                       // remove o sufixo vazio
    return sa;
}

vi kasai(const string& s, const vi& sa) {
    int n = sz(s), h = 0;
    vi rank(n), lcp(max(n - 1, 0));
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    for (int i = 0; i < n; i++) {               // sufixos em ordem de início
        if (rank[i] == n - 1) { h = 0; continue; }
        int j = sa[rank[i] + 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[rank[i]] = h;
        if (h > 0) h--;                         // o próximo perde 1 no máximo
    }
    return lcp;
}

// Número de substrings distintas: n(n+1)/2 - soma do lcp.
ll substrings_distintas(const string& s) {
    vi sa = suffix_array(s), lcp = kasai(s, sa);
    ll n = sz(s), r = n * (n + 1) / 2;
    for (int x : lcp) r -= x;
    return r;
}
