// CSES 1715 (Creating Strings II): strings distintas com todas as
// letras de s: n! / (c_a! c_b! ... c_z!) (multinomial). O(n).
// Cole aqui os binomiais da apostila (binomial.cpp):
#include "capitulos/11-combinatoria-e-probabilidade/codigos/binomial.cpp"

int main() {
    string s;
    cin >> s;
    vi cnt(26, 0);
    for (char ch : s) cnt[ch - 'a']++;
    Comb c(sz(s));
    cout << c.multinomial(cnt) << '\n';
}
