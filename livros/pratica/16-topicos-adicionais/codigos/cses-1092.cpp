// CSES 1092 (Two Sets): dividir 1..n em dois conjuntos de mesma soma.
// Possível se e só se n(n+1)/2 é par; guloso de n para baixo: põe i no
// primeiro conjunto enquanto cabe na metade. O(n).
int main() {
    ll n;
    cin >> n;
    ll total = n * (n + 1) / 2;
    if (total % 2) {
        cout << "NO\n";
    } else {
        ll falta = total / 2;
        vi a, b;
        for (int i = n; i >= 1; i--)
            if (i <= falta) a.push_back(i), falta -= i;
            else b.push_back(i);
        cout << "YES\n" << sz(a) << '\n';
        for (int i = 0; i < sz(a); i++) cout << a[i] << " \n"[i == sz(a) - 1];
        cout << sz(b) << '\n';
        for (int i = 0; i < sz(b); i++) cout << b[i] << " \n"[i == sz(b) - 1];
    }
}
