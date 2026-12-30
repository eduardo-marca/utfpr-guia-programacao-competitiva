// Codeforces 4A (Watermelon): dá para dividir w quilos em duas partes
// pares e positivas? Só se w é par e w > 2. O(1).
int main() {
    int w;
    cin >> w;
    cout << (w % 2 == 0 && w > 2 ? "YES" : "NO") << '\n';
}
