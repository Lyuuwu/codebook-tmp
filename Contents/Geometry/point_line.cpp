// 2D Point, Line & Segment (eps = 1e-9)
using ld = double;
const ld EPS = 1e-9;
int sgn(ld x) { return (x > EPS) - (x < -EPS); }

struct Pt {
    ld x = 0, y = 0;
    Pt operator+(Pt o) const { return {x + o.x, y + o.y}; }
    Pt operator-(Pt o) const { return {x - o.x, y - o.y}; }
    Pt operator*(ld k) const { return {x * k, y * k}; }
    Pt operator/(ld k) const { return {x / k, y / k}; }
    bool operator<(Pt o) const {
        return sgn(x - o.x) ? x < o.x : sgn(y - o.y) < 0;
    }
    bool operator==(Pt o) const {
        return sgn(x - o.x) == 0 && sgn(y - o.y) == 0;
    }
};

ld dot(Pt a, Pt b) { return a.x * b.x + a.y * b.y; }
ld cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
ld cross(Pt o, Pt a, Pt b) { return cross(a - o, b - o); }
ld norm2(Pt a) { return dot(a, a); }
ld abs(Pt a) { return sqrt(norm2(a)); }
Pt perp(Pt a) { return {-a.y, a.x}; } // CCW 90 deg
Pt rot(Pt a, ld rad) {
    return {a.x * cos(rad) - a.y * sin(rad),
            a.x * sin(rad) + a.y * cos(rad)};
}

// Polar angle sort in [0, 2pi) around origin
bool half(Pt p) { return sgn(p.y) ? p.y < 0 : p.x < 0; }
bool polar_cmp(Pt a, Pt b) {
    bool ha = half(a), hb = half(b);
    return ha != hb ? ha < hb : cross(a, b) > 0;
}

bool on_seg(Pt p, Pt a, Pt b) {
    return sgn(cross(a, b, p)) == 0 &&
           sgn(dot(p - a, p - b)) <= 0;
}

bool seg_inter(Pt a, Pt b, Pt c, Pt d) {
    int c1 = sgn(cross(a, b, c)), c2 = sgn(cross(a, b, d));
    int c3 = sgn(cross(c, d, a)), c4 = sgn(cross(c, d, b));
    if (c1 * c2 < 0 && c3 * c4 < 0) return true;
    return on_seg(c, a, b) || on_seg(d, a, b) ||
           on_seg(a, c, d) || on_seg(b, c, d);
}

// Intersection of lines ab and cd (assumes non-parallel)
Pt line_inter(Pt a, Pt b, Pt c, Pt d) {
    ld s1 = cross(a, b, c), s2 = cross(a, b, d);
    return (c * s2 - d * s1) / (s2 - s1);
}

ld pt_seg_dist(Pt p, Pt a, Pt b) {
    if (a == b) return abs(p - a);
    if (sgn(dot(b - a, p - a)) < 0) return abs(p - a);
    if (sgn(dot(a - b, p - b)) < 0) return abs(p - b);
    return fabs(cross(a, b, p)) / abs(b - a);
}
