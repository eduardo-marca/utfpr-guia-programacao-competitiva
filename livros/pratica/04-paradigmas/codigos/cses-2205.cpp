// CSES 2205 (Gray Code): as 2^n strings de n bits, cada uma diferindo da
// anterior em exatamente um bit. Código refletido: a lista de n bits é a
// de n - 1 bits com 0 na frente, seguida da mesma lista AO CONTRÁRIO com
// 1 na frente. Equivale a g(i) = i ^ (i >> 1). O(2^n n).
int main() {
    int n;
    cin >> n;
    string s;
    for (int i = 0; i < (1 << n); i++) {
        int g = i ^ (i >> 1);
        s.clear();
        for (int b = n - 1; b >= 0; b--) s += char('0' + (g >> b & 1));
        cout << s << '\n';
    }
}
