// Crivo de Eratóstenes: primos até n. O(n log log n).
// eh_primo[i] para 0 <= i <= n.
vector<bool> crivo(int n) {
    vector<bool> eh_primo(n + 1, true);
    eh_primo[0] = false;
    if (n >= 1) eh_primo[1] = false;
    for (ll i = 2; i * i <= n; i++)
        if (eh_primo[i])
            for (ll j = i * i; j <= n; j += i) eh_primo[j] = false;
    return eh_primo;
}

// Crivo linear: menor fator primo spf[i] de cada 2 <= i <= n e a lista
// de primos, em O(n). Cada composto é marcado uma única vez, pelo seu
// menor fator primo. spf permite fatorar qualquer x <= n em O(log x).
struct CrivoLinear {
    vi spf, primos;
    CrivoLinear(int n) : spf(n + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (spf[i] == 0) spf[i] = i, primos.push_back(i);
            for (int p : primos) {
                if (p > spf[i] || (ll)i * p > n) break;
                spf[i * p] = p;
            }
        }
    }
};
