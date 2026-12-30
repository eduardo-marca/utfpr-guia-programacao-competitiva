// Codeforces 1A (Theatre Square): quantos ladrilhos a x a cobrem uma
// praça n x m (podem passar da borda)? ceil(n/a) * ceil(m/a), com
// divisão inteira arredondada para cima. O(1).
int main() {
    ll n, m, a;
    cin >> n >> m >> a;
    cout << ((n + a - 1) / a) * ((m + a - 1) / a) << '\n';
}
