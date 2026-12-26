// Ordenação por inserção: O(n^2) no pior caso; O(n + inversões) em geral,
// portanto rápida em vetores quase ordenados.
void insertion_sort(vector<int>& v) {
    for (int i = 1; i < sz(v); i++) {
        int x = v[i], j = i - 1;
        while (j >= 0 && v[j] > x) {   // desloca os maiores para a direita
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = x;                  // insere x na posição certa
    }
}
