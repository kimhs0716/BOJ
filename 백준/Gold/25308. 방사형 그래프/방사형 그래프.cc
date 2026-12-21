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

struct Point {
    ld x, y;
    Point operator+(Point rhs) {
        return {x+rhs.x, y+rhs.y};
    }
    Point operator-(Point rhs) {
        return {x-rhs.x, y-rhs.y};
    }
    Point operator*(ld t) {
        return {t*x, t*y};
    }
};

ld cross(Point a, Point b) {
    return a.x*b.y - a.y*b.x;
}

ll ccw(Point a, Point b, Point c) {
    ld ret = cross(b-a, c-a);
    if (ret > eps) return 1;
    if (ret < -eps) return -1;
    return 0;
}

void solve(ll tc) {
    ll i, j;
    vl arr(8);
    for (auto &x : arr) cin>>x;
    vl perm(8);
    iota(perm.begin(), perm.end(), 0);
    vector<Point> pts(8);
    vd s(8), c(8);
    const ld pi = 3.14159265358979;
    for (i=0;i<8;i++) {
        s[i] = sin(pi/4*i);
        c[i] = cos(pi/4*i);
    }
    ll ans = 0;
    do {
        for (i=0;i<8;i++) {
            pts[i] = {c[i]*arr[perm[i]], s[i]*arr[perm[i]]};
        }
        bool flag = true;
        for (i=0;i<8;i++) {
            if (ccw(pts[i], pts[(i+1)%8], pts[(i+2)%8])==-1)
                flag = false;
        }
        if (flag) ans++;
    } while (next_permutation(perm.begin(), perm.end()));
    cout<<ans<<endl;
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
