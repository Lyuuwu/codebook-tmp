// 2-SAT via Tarjan SCC: O(n + m), 0-indexed variables [0, n-1]
// Node 2*x = (x is false), Node 2*x+1 = (x is true)
struct TwoSAT {
    int n, timer = 0, scc_cnt = 0;
    vector<vector<int>> g;
    vector<int> dfn, low, comp, st, ans;

    TwoSAT(int n) : n(n), g(2 * n), dfn(2 * n), low(2 * n),
                    comp(2 * n, -1), ans(n) {}

    // Clause: (x == vx) OR (y == vy)
    void add_or(int x, bool vx, int y, bool vy) {
        int u = 2 * x + vx, v = 2 * y + vy;
        g[u ^ 1].push_back(v);
        g[v ^ 1].push_back(u);
    }

    void add_imp(int x, bool vx, int y, bool vy) {
        add_or(x, !vx, y, vy);
    }

    void dfs(int u) {
        dfn[u] = low[u] = ++timer;
        st.push_back(u);
        for (int v : g[u]) {
            if (!dfn[v]) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            } else if (comp[v] == -1) {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (low[u] == dfn[u]) {
            while (true) {
                int v = st.back(); st.pop_back();
                comp[v] = scc_cnt;
                if (v == u) break;
            }
            ++scc_cnt;
        }
    }

    bool solve() {
        for (int i = 0; i < 2 * n; ++i)
            if (!dfn[i]) dfs(i);
        for (int i = 0; i < n; ++i) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            // Tarjan outputs SCCs in reverse topological order
            ans[i] = comp[2 * i + 1] < comp[2 * i];
        }
        return true;
    }
};
