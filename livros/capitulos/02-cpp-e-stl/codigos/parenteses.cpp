// A sequência de (), [] e {} está balanceada? Cada fechamento precisa
// casar com a última abertura que ainda não foi fechada. O(n).
bool balanceada(const string& s) {
    stack<char> abertos;                  // aberturas à espera do par
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            abertos.push(c);
            continue;
        }
        if (abertos.empty()) return false;         // fecha sem ter aberto
        char a = abertos.top();
        abertos.pop();
        bool par = (a == '(' && c == ')') || (a == '[' && c == ']') ||
                   (a == '{' && c == '}');
        if (!par) return false;                    // fecha o tipo errado
    }
    return abertos.empty();               // sobrou alguém sem fechar?
}
