// Final 2024 A (Append and Panic!): tamanho menos letras distintas. O(|S|).
int main() {
    string s;
    cin >> s;
    cout << sz(s) - sz(set<char>(all(s))) << '\n';
}
