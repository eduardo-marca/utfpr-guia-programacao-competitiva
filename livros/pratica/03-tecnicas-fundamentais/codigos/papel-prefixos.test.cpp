// Confere os números do exercício de papel "papel-prefixos".
int main() {
    vll a = {3, -1, 4, -3, 2, -5};
    vll p(7, 0);
    for (int i = 0; i < 6; i++) p[i + 1] = p[i] + a[i];
    assert((p == vll{0, 3, 2, 6, 3, 5, 0}));                 // (a)
    assert(p[5] - p[1] == 2 && -1 + 4 - 3 + 2 == 2);        // (b)
    int zeros = 0;                                           // (c)
    for (int l = 0; l < 6; l++)
        for (int r = l; r < 6; r++) zeros += (p[r + 1] - p[l] == 0);
    assert(zeros == 2);
    vll d(7, 0);                                             // (d)
    d[1] += 2, d[4] -= 2;   // +2 em [1, 3]
    d[0] += 5, d[1] -= 5;   // +5 em [0, 0]
    d[2] -= 1, d[6] += 1;   // -1 em [2, 5]
    assert((d == vll{5, -3, -1, 0, -2, 0, 1}));
    vll b(6);
    ll s = 0;
    for (int i = 0; i < 6; i++) b[i] = (s += d[i]);
    assert((b == vll{5, 2, 1, 1, -1, -1}));
}
