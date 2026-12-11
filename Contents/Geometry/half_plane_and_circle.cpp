// Requires Pt, sgn, cross, perp, line_inter, abs, polar_cmp

// Half-plane: left side of directed line a -> b
struct Line {
    Pt a, b;
    Pt dir() const { return b - a; }
};

bool on_left(const Line &l, Pt p) {
    return sgn(cross(l.a, l.b, p)) >= 0;
}

// Half-plane intersection: O(n log n), returns CCW convex polygon
vector<Pt> half_plane_inter(vector<Line> ls) {
    sort(ls.begin(), ls.end(), [](const Line &u, const Line &v) {
        Pt du = u.dir(), dv = v.dir();
        bool hu = half(du), hv = half(dv);
        if (hu != hv) return hu < hv;
        int c = sgn(cross(du, dv));
        if (c != 0) return c > 0;
        return sgn(cross(u.a, u.b, v.a)) < 0;
    });
    deque<Line> q;
    auto inter = [](const Line &u, const Line &v) {
        return line_inter(u.a, u.b, v.a, v.b);
    };
    for (const auto &l : ls) {
        if (!q.empty() && sgn(cross(q.back().dir(), l.dir())) == 0 &&
            sgn(dot(q.back().dir(), l.dir())) > 0) continue;
        while (q.size() >= 2 &&
               !on_left(l, inter(q[q.size() - 2], q.back())))
            q.pop_back();
        while (q.size() >= 2 && !on_left(l, inter(q[0], q[1])))
            q.pop_front();
        q.push_back(l);
    }
    while (q.size() >= 3 &&
           !on_left(q.front(), inter(q[q.size() - 2], q.back())))
        q.pop_back();
    if (q.size() < 3) return {};
    vector<Pt> poly;
    for (size_t i = 0; i < q.size(); ++i)
        poly.push_back(inter(q[i], q[(i + 1) % q.size()]));
    return poly;
}

// Minimum Enclosing Circle (Welzl): expected O(n)
struct Circle { Pt o; ld r; };

Pt circumcenter(Pt a, Pt b, Pt c) {
    Pt ab = (a + b) * 0.5, ac = (a + c) * 0.5;
    return line_inter(ab, ab + perp(b - a),
                      ac, ac + perp(c - a));
}

Circle min_enclosing_circle(vector<Pt> p) {
    mt19937 rng(42);
    shuffle(p.begin(), p.end(), rng);
    Circle c = {{0, 0}, 0};
    auto in = [&](Pt q) { return sgn(abs(q - c.o) - c.r) <= 0; };
    for (size_t i = 0; i < p.size(); ++i) {
        if (in(p[i])) continue;
        c = {p[i], 0};
        for (size_t j = 0; j < i; ++j) {
            if (in(p[j])) continue;
            c = {(p[i] + p[j]) * 0.5, abs(p[i] - p[j]) * 0.5};
            for (size_t k = 0; k < j; ++k) {
                if (in(p[k])) continue;
                Pt o = circumcenter(p[i], p[j], p[k]);
                c = {o, abs(o - p[i])};
            }
        }
    }
    return c;
}
