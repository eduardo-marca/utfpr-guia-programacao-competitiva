// SOS DP (soma sobre subconjuntos). f tem tamanho 2^n, indexado por máscara.
//   sos_sub(f, n): f[m] <- soma de f[s] para toda submáscara s de m
//   sos_sup(f, n): f[m] <- soma de f[s] para toda supermáscara s de m
//   inv_sub / inv_sup: inversas (transformada de Möbius em subconjuntos)
// Cada uma O(n 2^n). Para mínimo/máximo, troque += por min/max (essas
// não têm inversa).
void sos_sub(vll& f, int n) {
    for (int b = 0; b < n; b++)          // depois do passo b, f[m] soma as
        for (int m = 0; m < (1 << n); m++)   // s que diferem de m só nos
            if (m >> b & 1) f[m] += f[m ^ (1 << b)];  // bits 0..b
}
void sos_sup(vll& f, int n) {
    for (int b = 0; b < n; b++)
        for (int m = 0; m < (1 << n); m++)
            if (!(m >> b & 1)) f[m] += f[m | (1 << b)];
}
void inv_sub(vll& f, int n) {
    for (int b = 0; b < n; b++)
        for (int m = 0; m < (1 << n); m++)
            if (m >> b & 1) f[m] -= f[m ^ (1 << b)];
}
void inv_sup(vll& f, int n) {
    for (int b = 0; b < n; b++)
        for (int m = 0; m < (1 << n); m++)
            if (!(m >> b & 1)) f[m] -= f[m | (1 << b)];
}
