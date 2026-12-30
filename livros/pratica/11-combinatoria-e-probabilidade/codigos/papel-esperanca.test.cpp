// Confere o exercício de papel "papel-esperanca" por enumeração exata.
int main() {
    // (a) soma de dois dados: 7
    double s = 0;
    for (int a = 1; a <= 6; a++) for (int b = 1; b <= 6; b++) s += a + b;
    assert(fabs(s / 36 - 7) < 1e-12);
    // (b) valores distintos em 3 lançamentos de um dado:
    //     6 (1 - (5/6)^3) = 91/36
    double d = 0;
    for (int a = 1; a <= 6; a++) for (int b = 1; b <= 6; b++)
        for (int c = 1; c <= 6; c++) d += set<int>{a, b, c}.size();
    assert(fabs(d / 216 - 91.0 / 36) < 1e-12);
    // (c) maior de dois dados: 161/36
    double m = 0;
    for (int a = 1; a <= 6; a++) for (int b = 1; b <= 6; b++) m += max(a, b);
    assert(fabs(m / 36 - 161.0 / 36) < 1e-12);
    // (d) lançamentos até sair 6: 6 (geométrica); simulação conferida
    //     pela série sum k (5/6)^(k-1) (1/6)
    double g = 0;
    for (int k = 1; k < 2000; k++) g += k * pow(5.0 / 6, k - 1) / 6;
    assert(fabs(g - 6) < 1e-9);
    // (e) recordes numa permutação de 4: H_4 = 25/12
    vi p = {1, 2, 3, 4};
    double r = 0;
    int cnt = 0;
    do {
        int mx = 0;
        for (int x : p) if (x > mx) mx = x, r++;
        cnt++;
    } while (next_permutation(all(p)));
    assert(cnt == 24 && fabs(r / 24 - 25.0 / 12) < 1e-12);
}
