// CSES 1141 (Playlist): maior trecho de músicas seguidas sem repetição.
// Janela [l, r]; um map guarda a última posição de cada música: ao ver
// uma repetida dentro da janela, l pula para depois dela. O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    map<int, int> ultima;  // última posição em que cada música apareceu
    int l = 0, melhor = 0;
    for (int r = 0; r < n; r++) {
        int k;
        cin >> k;
        auto it = ultima.find(k);
        if (it != ultima.end() && it->second >= l) l = it->second + 1;
        ultima[k] = r;
        melhor = max(melhor, r - l + 1);
    }
    cout << melhor << '\n';
}
