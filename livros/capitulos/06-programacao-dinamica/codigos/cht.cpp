// Convex Hull Trick (versão monotônica): mínimo de retas y = m x + b.
// As retas devem chegar em ordem DECRESCENTE de inclinação m (iguais
// são permitidas). query(x): mínimo em x, O(log n) por busca binária;
// add: O(1) amortizado. Para máximo, insira (-m, -b) e negue a resposta.
// Se os x das consultas também forem monotônicos, um ponteiro que só
// avança substitui a busca binária (O(1) amortizado).
struct CHT {
    vll M, B;
    // a última reta é inútil se a nova cruza a penúltima antes dela
    bool inutil(ll m, ll b) {
        int i = sz(M) - 2, j = sz(M) - 1;
        return (__int128)(b - B[i]) * (M[i] - M[j]) <=
               (__int128)(B[j] - B[i]) * (M[i] - m);
    }
    void add(ll m, ll b) {
        if (!M.empty() && M.back() == m) {   // paralela: fica a de menor b
            if (B.back() <= b) return;
            M.pop_back(), B.pop_back();
        }
        while (sz(M) >= 2 && inutil(m, b)) M.pop_back(), B.pop_back();
        M.push_back(m), B.push_back(b);
    }
    ll query(ll x) {                         // exige ao menos uma reta
        int lo = 0, hi = sz(M) - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (M[mid] * x + B[mid] >= M[mid + 1] * x + B[mid + 1])
                lo = mid + 1;            // a próxima reta é melhor em x
            else hi = mid;
        }
        return M[lo] * x + B[lo];
    }
};
