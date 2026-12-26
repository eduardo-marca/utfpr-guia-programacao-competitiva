// Sequências clássicas de contagem módulo P, por recorrência (tabelas).

// Catalan: C_0 = 1, C_{n+1} = sum_{i=0..n} C_i C_{n-i}. O(n^2).
// (Com fatoriais: C_n = C(2n, n) / (n + 1), em O(1) por termo.)
vll catalan(int n, ll P) {
    vll c(n + 1, 0);
    c[0] = 1 % P;
    for (int m = 1; m <= n; m++)
        for (int i = 0; i < m; i++) c[m] = (c[m] + c[i] * c[m - 1 - i]) % P;
    return c;
}

// Stirling de 2ª espécie S[n][k]: partições de n elementos em k blocos
// não vazios. S[n][k] = k S[n-1][k] + S[n-1][k-1]. O(n^2).
vector<vll> stirling2(int n, ll P) {
    vector<vll> S(n + 1, vll(n + 1, 0));
    S[0][0] = 1 % P;
    for (int i = 1; i <= n; i++)
        for (int k = 1; k <= i; k++)
            S[i][k] = (k * S[i - 1][k] + S[i - 1][k - 1]) % P;
    return S;
}

// Stirling de 1ª espécie (sem sinal) s[n][k]: permutações de n elementos
// com exatamente k ciclos. s[n][k] = (n-1) s[n-1][k] + s[n-1][k-1]. O(n^2).
vector<vll> stirling1(int n, ll P) {
    vector<vll> s(n + 1, vll(n + 1, 0));
    s[0][0] = 1 % P;
    for (int i = 1; i <= n; i++)
        for (int k = 1; k <= i; k++)
            s[i][k] = ((i - 1) * s[i - 1][k] + s[i - 1][k - 1]) % P;
    return s;
}

// Bell B_n: partições de n elementos (soma de S[n][k] em k), pelo
// triângulo de Bell: cada linha começa no último da anterior. O(n^2).
vll bell(int n, ll P) {
    vll B(n + 1), linha = {1 % P};
    B[0] = 1 % P;
    for (int i = 1; i <= n; i++) {
        vll nova = {linha.back()};
        for (ll x : linha) nova.push_back((nova.back() + x) % P);
        linha = nova;
        B[i] = linha[0];
    }
    return B;
}
