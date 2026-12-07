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

struct SEG {
    struct Node {
        ll l, r, a, b;
    };
    Node merge(Node l, Node r) {
        return {
            l.a ? l.l+r.l : l.l,
            r.a ? r.r+l.r : r.r,
            l.a && r.a,
            max({l.b, r.b, l.r+r.l})
        };
    }
    ll n;
    vector<Node> seg;
    SEG(ll n) : n(n), seg(n<<2) {}
    void update(ll i, ll l, ll r, ll t, ll v) {
        if (l==r) {
            seg[i] = {v, v, v, v};
            return;
        }
        ll m = (l+r)>>1;
        if (t<=m) update(i<<1, l, m, t, v);
        else update(i<<1|1, m+1, r, t, v);
        seg[i] = merge(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll t, ll v) {
        update(1, 0, n-1, t, v);
    }
    Node query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return {0, 0, 1, 0};
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return merge(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    ll query() {
        return seg[1].b;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    map<ll, pair<vl, vl>> q;
    for (i=0;i<n;i++) {
        ll s, e; cin>>s>>e;
        q[s].first.push_back(i);
        q[e+1].second.push_back(i);
    }
    SEG seg(n);
    map<ll, ll> stamp;
    ll ans = -1;
    for (auto &[t, p] : q) {
        auto &[in, out] = p;
        for (auto x : in) seg.update(x, 1);
        for (auto x : out) seg.update(x, 0);
        stamp[t] = seg.query();
        ans = max(ans, seg.query());
    }
    ll cnt = 0;
    for (auto it=stamp.begin(); next(it)!=stamp.end(); it++) {
        if (it->second==ans)
            cnt += next(it)->first - it->first;
    }
    cout<<ans<<' '<<cnt<<endl;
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
