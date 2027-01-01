// Técnica de dois ponteiros: três aplicações clássicas. As duas primeiras
// são O(n); a terceira (3SUM) repete a primeira n vezes: O(n^2).

// (1) Par com soma x num vetor ORDENADO: índices {i, j} com i < j,
//     ou {-1, -1} se não existir. O(n).
pii par_com_soma(const vll& a, ll x) {
    int i = 0, j = sz(a) - 1;
    while (i < j) {
        ll s = a[i] + a[j];
        if (s == x) return {i, j};
        if (s < x) i++;          // precisa de uma soma maior
        else j--;                // precisa de uma soma menor
    }
    return {-1, -1};
}

// (2) Tamanho do maior subvetor com soma <= S, para valores NÃO negativos.
//     Cada ponteiro só anda para a frente: O(n).
int maior_subvetor_soma_ate(const vll& a, ll S) {
    int melhor = 0;
    ll soma = 0;
    for (int l = 0, r = 0; r < sz(a); r++) {
        soma += a[r];                          // inclui a[r] na janela
        while (soma > S) soma -= a[l++];       // encolhe pela esquerda
        melhor = max(melhor, r - l + 1);
    }
    return melhor;
}

// (3) 3SUM: existem i < j < k com a[i] + a[j] + a[k] == x?  O(n^2).
bool tres_soma(vll a, ll x) {
    sort(all(a));
    int n = sz(a);
    for (int i = 0; i < n; i++) {
        int j = i + 1, k = n - 1;              // (1) no restante do vetor
        while (j < k) {
            ll s = a[i] + a[j] + a[k];
            if (s == x) return true;
            if (s < x) j++;
            else k--;
        }
    }
    return false;
}
