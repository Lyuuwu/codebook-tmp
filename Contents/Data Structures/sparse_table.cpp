// Sparse Table (RMQ): O(n log n) build, O(1) query on [l, r]
// Change min to max / __gcd for other idempotent operations
template <class T>
struct SparseTable {
    vector<vector<T>> st;

    SparseTable() = default;
    SparseTable(const vector<T> &a) { build(a); }

    void build(const vector<T> &a) {
        int n = a.size(), K = __lg(max(n, 1)) + 1;
        st.assign(K, vector<T>(n));
        st[0] = a;
        for (int k = 1; k < K; ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                st[k][i] = min(st[k - 1][i],
                               st[k - 1][i + (1 << (k - 1))]);
    }

    T query(int l, int r) const { // inclusive [l, r]
        int k = __lg(r - l + 1);
        return min(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
