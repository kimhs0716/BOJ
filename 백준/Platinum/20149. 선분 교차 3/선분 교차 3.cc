#include <bits/stdc++.h>

#pragma GCC optimize("O3,unroll-loops")

using namespace std;

using ll = long long;
using vl = vector<ll>;
using vvl = vector<vl>;
using pll = pair<ll, ll>;
using ld = long double;
using vd = vector<ld>;
using ull = unsigned long long;
using vp = vector<pll>;
using vvp = vector<vp>;
using tlll = array<ll, 3>;

#define endl '\n'

void setup() {
#ifdef KIMHS
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#else
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
#endif
}

template <typename T>
ostream& operator<<(ostream &os, vector<T> arr) {
    if (arr.size()==0) return os<<"()";
    os<<'(';
    for (ll i=0;i<arr.size()-1;i++) os<<arr[i]<<' ';
    if (arr.size()) os<<arr.back();
    return os<<')';
}

constexpr ll MOD = 1e9+7;
// constexpr ll MOD = 998'244'353;
constexpr ll INF = 4e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

const ld pi = acosl(-1.L);

// 실수의 부호
ll sgn(ld x) {
    if (x>eps) return 1;
    if (x<-eps) return -1;
    return 0;
}

struct Point {
    ld x, y;
    Point operator+(Point rhs) const {
        return {x+rhs.x, y+rhs.y};
    }

    Point operator-(Point rhs) const {
        return {x-rhs.x, y-rhs.y};
    }

    Point operator*(ld t) const {
        return {t*x, t*y};
    }

    Point operator/(ld t) const {
        return {x/t, y/t};
    }

    bool operator<(Point rhs) const {
        return tie(x,y)<tie(rhs.x,rhs.y);
    }
    bool operator==(Point rhs) const {
        return x==rhs.x && y==rhs.y;
    }
    friend istream& operator>>(istream& is, Point& p) {
        return is>>p.x>>p.y;
    }
};

struct Segment {
    Point a, b;
};

struct Line { // a!=b
    Point a, b;
};
// 내적
ld dot(Point a, Point b) {
    return a.x*b.x+a.y*b.y;
}

// 외적
ld cross(Point a, Point b) {
    return a.x*b.y-a.y*b.x;
}

// 길이의 제곱
ld norm2(Point a) {
    return dot(a, a);
}

// 거리의 제곱
ld dist2(Point a, Point b) {
    return norm2(a-b);
}

// 반시계 90도 회전
Point perp(Point a) {
    return {-a.y, a.x};
}

// 반시계 theta 회전 (radian)
Point rotate(Point a, ld t) {
    return a*cosl(t)+perp(a)*sinl(t);
}

// 방향 판별
ll ccw(Point a, Point b, Point c) {
    return sgn(cross(b-a, c-a));
}

// 점의 선분 포함 여부
bool on_seg(Point p, Segment s) {
    if (ccw(s.a,s.b,p)!=0) return false;
    return min(s.a.x,s.b.x)-eps<=p.x && p.x<=max(s.a.x,s.b.x)+eps
        && min(s.a.y,s.b.y)-eps<=p.y && p.y<=max(s.a.y,s.b.y)+eps;
}

// 선분 교차 (끝점 포함)
bool seg_seg(Segment s, Segment t) {
    auto [a, b] = s;
    auto [c, d] = t;
    ll u = ccw(a, b, c), v = ccw(a, b, d), w = ccw(c, d, a), z = ccw(c, d, b);
    return (u*v<0 && w*z<0) || on_seg(c, s) || on_seg(d, s) || on_seg(a, t) || on_seg(b, t);
}

// 점의 직선 포함 여부
bool on_line(Point p, Line l) {
    return ccw(l.a, l.b, p)==0;
}

// 선분과 직선 교차
bool seg_line(Segment s, Line l) {
    return ccw(l.a, l.b, s.a)*ccw(l.a, l.b, s.b)<=0;
}

// 평행 여부
bool parallel(Line l, Line m) {
    return sgn(cross(l.b-l.a, m.b-m.a))==0;
}

// 일치 여부
bool coincident(Line l, Line m) {
    return parallel(l, m) && on_line(m.a, l);
}

// 유일한 직선 교점 (평행하지 않음)
Point intersection(Line l, Line m) {
    Point u = l.b-l.a, v = m.b-m.a;
    return l.a+u*(cross(m.a-l.a, v)/cross(u, v));
}

// 정사영
Point projection(Point p, Line l) {
    Point v = l.b-l.a;
    return l.a+v*(dot(p-l.a, v)/norm2(v));
}

// 대칭이동
Point reflection(Point p, Line l) {
    return projection(p, l)*2-p;
}

// 점과 직선 거리 제곱
ld dist2(Point p, Line l) {
    ld c = cross(l.b-l.a, p-l.a);
    return c*c/norm2(l.b-l.a);
}

// 점과 선분 거리 제곱
ld dist2(Point p, Segment s) {
    Point v = s.b-s.a;
    ld n = norm2(v);
    if (n<=eps*eps) return dist2(p, s.a);
    return dist2(p, s.a+v*clamp(dot(p-s.a, v)/n, 0.L, 1.L));
}

// 두 선분 거리 제곱
ld dist2(Segment s, Segment t) {
    if (seg_seg(s, t)) return 0;
    return min({dist2(s.a, t), dist2(s.b, t), dist2(t.a, s), dist2(t.b, s)});
}

// 선분 교점 유형 (0: 없음, 1: 한 점, 2: 겹침); ret는 1일 때만 유효
pair<ll, Point> seg_intersection(Segment s, Segment t) {
    if (!seg_seg(s, t)) return {0, {0, 0}};
    Line l{s.a, s.b}, m{t.a, t.b};
    if (!parallel(l, m)) {
        return {1, intersection(l, m)};
    }

    vector<Point> p;
    for (Point a : {s.a,s.b,t.a,t.b}) {
        if (on_seg(a,s) && on_seg(a,t)) p.push_back(a);
    }
    if (p.empty()) return {0, {0, 0}};
    Point ret = p[0];
    for (Point a : p) if (dist2(a, ret)> eps*eps) return {2, ret};
    return {1, ret};
}


void solve(ll tc) {
    ll i, j;
    Point p1, p2; cin>>p1>>p2;
    Point p3, p4; cin>>p3>>p4;
    auto [res, p] = seg_intersection({p1, p2}, {p3, p4});
    if (res==0) {
        cout<<0<<endl;
    }
    else if (res == 1) {
        cout<<1<<endl;
        cout<<fixed<<setprecision(10);
        cout<<p.x<<' '<<p.y<<endl;
    }
    else cout<<1<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    // cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
