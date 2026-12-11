// Suffix Automaton (SAM): O(n), lowercase 'a'-'z'
struct SAM {
    struct Node {
        int link = -1, len = 0, cnt = 0;
        array<int, 26> nxt{};
        Node() { nxt.fill(-1); }
    };
    vector<Node> st;
    int last = 0;

    SAM(int maxn = 0) {
        st.reserve(2 * maxn + 1);
        st.emplace_back();
    }

    void extend(char ch) {
        int c = ch - 'a', cur = st.size();
        st.emplace_back();
        st[cur].len = st[last].len + 1;
        st[cur].cnt = 1;
        int p = last;
        while (p != -1 && st[p].nxt[c] == -1) {
            st[p].nxt[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].nxt[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 0;
                while (p != -1 && st[p].nxt[c] == q) {
                    st[p].nxt[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    // Number of distinct non-empty substrings
    long long distinct_substrings() const {
        long long ans = 0;
        for (size_t i = 1; i < st.size(); ++i)
            ans += st[i].len - st[st[i].link].len;
        return ans;
    }

    // Compute endpos size (occurrence count) for each state
    void build_cnt() {
        int m = st.size();
        vector<int> ord(m);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) {
            return st[a].len > st[b].len;
        });
        for (int u : ord)
            if (st[u].link != -1) st[st[u].link].cnt += st[u].cnt;
    }
};
