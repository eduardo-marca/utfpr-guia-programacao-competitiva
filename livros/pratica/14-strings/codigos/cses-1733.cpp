// CSES 1733 (Finding Periods): todos os períodos p (s[i] = s[i + p]
// sempre que ambos existem), em ordem crescente. p é período se e só
// se o sufixo que começa em p é prefixo de s: z[p] = n - p. O(n).
// Cole aqui a função Z da apostila (z.cpp):
#include "capitulos/14-strings/codigos/z.cpp"

int main() {
    string s;
    cin >> s;
    int n = sz(s);
    vi z = funcao_z(s);
    for (int p = 1; p < n; p++)
        if (p + z[p] == n) cout << p << ' ';
    cout << n << '\n';                  // a string toda é sempre período
}
