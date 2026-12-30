// Merge sort que também conta inversões (pares i < j com a[i] > a[j]).
// Ordena a[l..r) e devolve o número de inversões. O(n log n).
// Uso: vll tmp(sz(a)); ll inv = merge_sort(a, tmp, 0, sz(a));
ll merge_sort(vll& a, vll& tmp, int l, int r) {
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    ll inv = merge_sort(a, tmp, l, m) + merge_sort(a, tmp, m, r);
    int i = l, j = m, k = l;
    while (i < m || j < r) {
        if (j == r || (i < m && a[i] <= a[j])) {
            tmp[k++] = a[i++];
        } else {
            inv += m - i;   // a[j] é menor que todos os a[i..m) restantes
            tmp[k++] = a[j++];
        }
    }
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    return inv;
}
