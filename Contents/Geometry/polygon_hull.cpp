// Requires Pt, sgn, cross, on_seg, norm2 from point_line.cpp

// Signed area (>0 if CCW)
ld polygon_area(const vector<Pt> &p) {
    ld s = 0;
    int n = p.size();
    for (int i = 0; i < n; ++i)
        s += cross(p[i], p[(i + 1) % n]);
    return s * 0.5;
}

// 2: on boundary, 1: inside, 0: outside
int point_in_polygon(Pt q, const vector<Pt> &p) {
    int n = p.size(), wn = 0;
    for (int i = 0; i < n; ++i) {
        Pt a = p[i], b = p[(i + 1) % n];
        if (on_seg(q, a, b)) return 2;
        int k = sgn(cross(a, b, q));
        int d1 = sgn(a.y - q.y), d2 = sgn(b.y - q.y);
        if (k > 0 && d1 <= 0 && d2 > 0) ++wn;
        if (k < 0 && d2 <= 0 && d1 > 0) --wn;
    }
    return wn != 0;
}

// Andrew's Monotone Chain (CCW, strictly convex)
vector<Pt> convex_hull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size();
    if (n <= 1) return p;
    vector<Pt> h;
    for (int i = 0; i < n; ++i) {
        while (h.size() >= 2 &&
               sgn(cross(h[h.size() - 2], h.back(), p[i])) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    int t = h.size();
    for (int i = n - 2; i >= 0; --i) {
        while ((int)h.size() > t &&
               sgn(cross(h[h.size() - 2], h.back(), p[i])) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}

// Rotating Calipers: max squared distance on CCW convex hull
ld convex_diameter2(const vector<Pt> &h) {
    int n = h.size();
    if (n <= 1) return 0;
    if (n == 2) return norm2(h[0] - h[1]);
    ld ans = 0;
    for (int i = 0, j = 1; i < n; ++i) {
        int ni = (i + 1) % n;
        while (sgn(cross(h[i], h[ni], h[(j + 1) % n]) -
                   cross(h[i], h[ni], h[j])) > 0)
            j = (j + 1) % n;
        ans = max({ans, norm2(h[i] - h[j]), norm2(h[ni] - h[j])});
    }
    return ans;
}
