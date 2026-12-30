// Fatoração de Lyndon (algoritmo de Duval) e rotação mínima.
// lyndon(s): posições de início dos fatores w1 >= w2 >= ... (cada wi é
// uma palavra de Lyndon: estritamente menor que todos os seus sufixos
// próprios). O(n).
vi lyndon(const string& s) {
    int n = sz(s), i = 0;
    vi inicio;
    while (i < n) {
        // s[i..j) é w^p + prefixo de w, com |w| = j - k
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            k = s[k] < s[j] ? i : k + 1;  // menor: tudo vira um só fator
            j++;
        }
        for (; i <= k; i += j - k) inicio.push_back(i);  // copia os w
    }
    return inicio;
}
// rotacao_minima(s): menor i tal que s[i..] + s[..i) é a menor rotação.
// Duas candidatas i < j: compara a partir delas; na primeira diferença
// em k, a maior e as k posições seguintes a ela são descartadas. O(n).
int rotacao_minima(const string& s) {
    int n = sz(s), i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n], b = s[(j + k) % n];
        if (a == b) { k++; continue; }
        if (a > b) i += k + 1;
        else j += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}
