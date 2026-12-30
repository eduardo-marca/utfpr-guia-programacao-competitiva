// CSES 1071 (Number Spiral): valor na linha y, coluna x da espiral.
// A camada z = max(y, x) tem os números de (z-1)^2 + 1 a z^2; nas
// camadas pares ela é percorrida de (1, z) até (z, z) e depois até
// (z, 1); nas ímpares, no sentido contrário. O(1) por consulta.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        ll y, x;
        cin >> y >> x;
        ll z = max(y, x), r;
        if (z % 2 == 0) r = (x == z) ? (z - 1) * (z - 1) + y : z * z - x + 1;
        else r = (y == z) ? (z - 1) * (z - 1) + x : z * z - y + 1;
        cout << r << '\n';
    }
}
