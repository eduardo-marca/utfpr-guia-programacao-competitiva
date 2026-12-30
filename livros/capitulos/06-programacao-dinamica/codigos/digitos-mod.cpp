// DP em dígitos iterativa, para x dado como string (até ~10^5 dígitos):
// quantos y em [0, x] têm a soma dos dígitos múltipla de D, módulo MOD.
// livre[r]: prefixos já menores que o de x com soma = r (mod D); rj: resto
// do prefixo igual ao de x. O(#dígitos * D * 10).
const ll MOD = 1e9 + 7;
ll conta_mod(const string& x, int D) {
    vll livre(D, 0);
    int rj = 0;
    for (char ch : x) {
        int c = ch - '0';
        vll nv(D, 0);
        for (int r = 0; r < D; r++) if (livre[r])       // livre continua livre
            for (int d = 0; d <= 9; d++)
                nv[(r + d) % D] = (nv[(r + d) % D] + livre[r]) % MOD;
        for (int d = 0; d < c; d++)                      // justo vira livre
            nv[(rj + d) % D] = (nv[(rj + d) % D] + 1) % MOD;
        rj = (rj + c) % D;
        livre = nv;
    }
    return (livre[0] + (rj == 0)) % MOD;    // conta o 0 e o próprio x
}
