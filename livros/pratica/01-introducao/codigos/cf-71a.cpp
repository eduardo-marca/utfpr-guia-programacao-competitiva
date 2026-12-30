// Codeforces 71A (Way Too Long Words): palavras com MAIS de 10 letras
// viram primeira letra + número de letras do meio + última letra.
// O(tamanho total).
int main() {
    int n;
    cin >> n;
    while (n--) {
        string s;
        cin >> s;
        if (sz(s) > 10) s = s[0] + to_string(sz(s) - 2) + s.back();
        cout << s << '\n';
    }
}
