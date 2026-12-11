// Double Rolling Hash: O(n) build, O(1) query on [l, r)
struct DoubleHash {
    static constexpr long long M1 = 1000000007, M2 = 1000000009;
    static constexpr long long B1 = 911382323,  B2 = 972663749;
    vector<long long> h1, h2, p1, p2;

    DoubleHash(const string &s) {
        int n = s.size();
        h1.assign(n + 1, 0); h2.assign(n + 1, 0);
        p1.assign(n + 1, 1); p2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            h1[i + 1] = (h1[i] * B1 + s[i]) % M1;
            h2[i + 1] = (h2[i] * B2 + s[i]) % M2;
            p1[i + 1] = p1[i] * B1 % M1;
            p2[i + 1] = p2[i] * B2 % M2;
        }
    }

    // Hash of s[l..r-1]
    pair<long long, long long> get(int l, int r) const {
        long long x1 = (h1[r] - h1[l] * p1[r - l]) % M1;
        long long x2 = (h2[r] - h2[l] * p2[r - l]) % M2;
        if (x1 < 0) x1 += M1;
        if (x2 < 0) x2 += M2;
        return {x1, x2};
    }
};
