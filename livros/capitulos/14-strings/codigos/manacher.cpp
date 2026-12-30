// Manacher: para cada centro, o raio do maior palíndromo. Trabalha em
// t = "#s0#s1#...#" (tamanho 2n+1), em que todo palíndromo tem tamanho
// ímpar. d[i] = raio em t; o palíndromo de s correspondente tem d[i] - 1
// caracteres e começa em (i - d[i] + 1) / 2. O(n).
vi manacher(const string& s) {
    string t = "#";
    for (char ch : s) t += ch, t += '#';
    int m = sz(t);
    vi d(m);
    // [l, r]: o palíndromo que termina mais à direita até agora
    for (int i = 0, l = 0, r = -1; i < m; i++) {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);  // espelho
        while (i - k >= 0 && i + k < m && t[i - k] == t[i + k]) k++;
        d[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
    }
    return d;
}

// Maior substring palíndroma: {início, tamanho}.
pii maior_palindromo(const string& s) {
    vi d = manacher(s);
    int best = 0, ini = 0;
    for (int i = 0; i < sz(d); i++)
        if (d[i] - 1 > best) best = d[i] - 1, ini = (i - d[i] + 1) / 2;
    return {ini, best};
}
