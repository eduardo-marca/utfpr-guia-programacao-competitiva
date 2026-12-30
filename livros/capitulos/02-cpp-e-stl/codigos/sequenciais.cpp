// vector, array, deque e string na prática.
int main() {
    vector<int> v;
    for (int i = 0; i < 5; i++) v.push_back(i * i);  // 0 1 4 9 16
    v.pop_back();                                    // 0 1 4 9
    cout << sz(v) << ' ' << v.back() << '\n';
    vector<int> w(3, 7);                             // {7, 7, 7}
    vector<vector<int>> g(2, vector<int>(3, 0));     // matriz 2x3 de zeros
    g[1][2] = 5;
    cout << w[0] + g[1][2] << '\n';
    v.insert(v.begin() + 1, 100);  // O(n): 0 100 1 4 9
    v.erase(v.begin());            // O(n): 100 1 4 9
    for (int x : v) cout << x << ' ';
    cout << '\n';

    array<int, 3> a = {3, 1, 2};   // tamanho fixo; aceita <, == e sort
    sort(all(a));
    cout << a[0] << a[1] << a[2] << '\n';

    deque<int> d = {2, 3};
    d.push_front(1);               // O(1) nas duas pontas: 1 2 3 4
    d.push_back(4);
    d.pop_front();
    cout << d.front() << ' ' << d.back() << ' ' << d[1] << '\n';

    string s = "maratona";
    s += "!";
    cout << s.substr(2, 4) << ' ' << s.find("ton") << ' ' << sz(s) << '\n';
    if (s.find("xyz") == string::npos) cout << "nao achou\n";
    int n = stoi("123");           // string -> int (stoll para long long)
    cout << to_string(n * 2) + "?" << '\n';
}
