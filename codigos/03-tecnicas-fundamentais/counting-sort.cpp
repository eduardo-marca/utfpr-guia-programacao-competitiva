// Ordenação por contagem: inteiros em [0, maxv]. O(n + maxv).
void counting_sort(vector<int>& v, int maxv) {
    vector<int> cnt(maxv + 1, 0);
    for (int x : v) cnt[x]++;          // quantas vezes cada valor aparece
    int k = 0;
    for (int x = 0; x <= maxv; x++)
        for (int c = 0; c < cnt[x]; c++) v[k++] = x;
}
