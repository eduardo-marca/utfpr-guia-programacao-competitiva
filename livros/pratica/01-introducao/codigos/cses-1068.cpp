// CSES 1068 (Weird Algorithm): imprime a sequência de Collatz a partir
// de n até chegar a 1. Os valores intermediários passam do limite do
// int (n = 113383 já chega a 2 482 111 348): long long. O(passos).
int main() {
    ll n;
    cin >> n;
    cout << n;
    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        cout << ' ' << n;
    }
    cout << '\n';
}
