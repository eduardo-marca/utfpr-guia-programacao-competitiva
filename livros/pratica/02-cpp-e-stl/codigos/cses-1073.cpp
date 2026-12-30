// CSES 1073 (Towers): cubos chegam em ordem; cada um vai para o topo de
// uma torre cujo topo é maior que ele, ou começa uma torre nova. Menor
// número de torres. Guloso: a torre de MENOR topo maior que o cubo.
// O(n log n).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    multiset<int> topos;
    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;
        auto it = topos.upper_bound(k);  // menor topo > k
        if (it != topos.end()) topos.erase(it);
        topos.insert(k);                 // k é o novo topo
    }
    cout << sz(topos) << '\n';
}
