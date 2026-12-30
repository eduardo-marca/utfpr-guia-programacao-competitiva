// set, multiset, map e unordered_map.
int main() {
    set<int> s = {5, 1, 3};
    s.insert(3);                          // já existe: nada muda
    cout << sz(s) << ' ' << *s.begin() << ' ' << *s.rbegin() << '\n';
    cout << s.count(5) << ' ' << s.count(4) << '\n';
    auto it = s.lower_bound(2);           // primeiro elemento >= 2
    cout << *it << '\n';
    if (s.upper_bound(5) == s.end()) cout << "nenhum > 5\n";
    s.erase(1);
    cout << *s.begin() << '\n';

    multiset<int> ms = {2, 2, 2, 7};
    ms.erase(ms.find(2));                 // remove UMA ocorrência
    cout << ms.count(2) << '\n';
    ms.erase(2);                          // remove TODAS as ocorrências
    cout << sz(ms) << '\n';

    map<string, int> freq;
    for (string w : {"oi", "ola", "oi"}) freq[w]++;  // [] cria com valor 0
    for (auto& [w, c] : freq) cout << w << ':' << c << ' ';
    cout << '\n';
    if (freq.count("tchau") == 0) cout << "sem tchau\n";  // não cria entrada
    cout << sz(freq) << ' ' << freq.lower_bound("ol")->first << '\n';

    unordered_map<int, int> um;           // O(1) em média, sem ordem
    um[10] = 1;
    cout << um.count(10) << ' ' << um.count(20) << '\n';
}
