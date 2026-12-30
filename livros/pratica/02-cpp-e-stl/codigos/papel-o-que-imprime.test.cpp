// Confere as respostas do exercício de papel "papel-o-que-imprime":
// cada item reproduz o trecho do enunciado e compara a saída.
int main() {
    {   // (a)
        multiset<int> ms = {3, 1, 3, 2, 3};
        ms.erase(3);
        assert(sz(ms) == 2);
    }
    {   // (b)
        map<string, int> m;
        if (m["x"] == 0) m["y"] = 1;
        assert(sz(m) == 2);
    }
    {   // (c)
        priority_queue<int> pq;
        priority_queue<int, vector<int>, greater<int>> pq2;
        for (int x : {5, 1, 8, 3}) pq.push(x), pq2.push(x);
        assert(pq.top() == 8 && pq2.top() == 1);
    }
    {   // (d)
        vi v = {1, 3, 3, 5, 7};
        int lo = lower_bound(all(v), 3) - v.begin();
        int hi = upper_bound(all(v), 3) - v.begin();
        int qt = upper_bound(all(v), 4) - v.begin();
        assert(lo == 1 && hi == 3 && hi - lo == 2 && qt == 3);
    }
    {   // (e)
        set<int> s = {10, 20, 30};
        auto it = s.lower_bound(25);
        assert(*it == 30 && *prev(it) == 20 && s.lower_bound(31) == s.end());
    }
    {   // (f)
        int x = -7;
        assert(x / 2 == -3 && x % 2 == -1);
    }
    {   // (g)
        assert(string("10") < string("9") && !(10 < 9));
        vector<string> w = {"9", "10", "100", "2"};
        sort(all(w));
        assert((w == vector<string>{"10", "100", "2", "9"}));
    }
}
