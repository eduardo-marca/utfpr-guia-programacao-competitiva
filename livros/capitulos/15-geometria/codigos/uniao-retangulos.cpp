// Área da união de retângulos com lados paralelos aos eixos, dados por
// {x1, y1, x2, y2} (x1 < x2, y1 < y2, inteiros). Varredura em x: uma
// segment tree sobre os y comprimidos guarda, em cada nó, quantos
// retângulos cobrem o nó inteiro (cnt) e o comprimento coberto (cob).
// O(n log n).
ll area_uniao(const vector<array<ll, 4>>& ret) {
    vll ys;
    for (auto& r : ret) ys.push_back(r[1]), ys.push_back(r[3]);
    sort(all(ys)), ys.erase(unique(all(ys)), ys.end());
    int m = sz(ys) - 1;                   // intervalos [ys[i], ys[i+1]]
    if (m <= 0) return 0;
    vi cnt(4 * m, 0);
    vll cob(4 * m, 0);
    auto upd = [&](auto&& self, int no, int l, int r, int ql, int qr,
                   int v) -> void {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) cnt[no] += v;
        else {
            int mid = (l + r) / 2;
            self(self, 2 * no, l, mid, ql, qr, v);
            self(self, 2 * no + 1, mid + 1, r, ql, qr, v);
        }
        if (cnt[no]) cob[no] = ys[r + 1] - ys[l];   // coberto inteiro
        else cob[no] = l == r ? 0 : cob[2 * no] + cob[2 * no + 1];
    };
    vector<array<ll, 4>> ev;              // {x, +1/-1, y1, y2}
    for (auto& r : ret) ev.push_back({r[0], 1, r[1], r[3]}),
                        ev.push_back({r[2], -1, r[1], r[3]});
    sort(all(ev));
    ll area = 0;
    for (int i = 0; i < sz(ev); i++) {
        if (i) area += cob[1] * (ev[i][0] - ev[i - 1][0]);
        int a = lower_bound(all(ys), ev[i][2]) - ys.begin();
        int b = lower_bound(all(ys), ev[i][3]) - ys.begin();
        upd(upd, 1, 0, m - 1, a, b - 1, (int)ev[i][1]);
    }
    return area;
}
