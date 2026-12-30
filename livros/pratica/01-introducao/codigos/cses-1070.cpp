// CSES 1070 (Permutations): permutação de 1..n sem dois vizinhos que
// diferem de 1, ou NO SOLUTION. Pares em ordem, depois ímpares: dentro
// de cada grupo a diferença é 2; na emenda, o maior par e o 1.
// Não há solução para n = 2 e n = 3. O(n).
int main() {
    int n;
    cin >> n;
    if (n == 2 || n == 3) {
        cout << "NO SOLUTION\n";
    } else {
        for (int i = 2; i <= n; i += 2) cout << i << ' ';
        for (int i = 1; i <= n; i += 2) cout << i << ' ';
        cout << '\n';
    }
}
