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
        ll g, dg, rep, lazy;
    };
    Node merge(const Node &l, const Node &r) {
        ll g = gcd(l.g, r.g);
        ll dg = gcd(l.dg, r.dg);
        dg = gcd(dg, l.rep-r.rep);
        ll rep = l.rep;
        return {g, dg, rep, 0};
    }
    ll n;
    vector<Node> seg;
    SEG(vl &a) : n(a.size()), seg(n<<2) {
        init(1, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vl &a) {
        if (l==r) {
            seg[i] = {a[l], 0, a[l], 0};
            return;
        }
        ll m = (l+r)>>1;
        init(i<<1, l, m, a);
        init(i<<1|1, m+1, r, a);
        seg[i] = merge(seg[i<<1], seg[i<<1|1]);
    }
    void push(ll i, ll l, ll r) {
        ll &lazy = seg[i].lazy;
        if (seg[i].lazy && l<r) {
            seg[i<<1].rep += lazy;
            seg[i<<1].g = gcd(seg[i<<1].dg, seg[i<<1].rep);
            seg[i<<1|1].rep += lazy;
            seg[i<<1|1].g = gcd(seg[i<<1|1].dg, seg[i<<1|1].rep);
            seg[i<<1].lazy += lazy;
            seg[i<<1|1].lazy += lazy;
        }
        lazy = 0;
    }
    void update(ll i, ll l, ll r, ll s, ll e, ll v) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            seg[i].rep += v;
            seg[i].g = gcd(seg[i].dg, seg[i].rep);
            seg[i].lazy += v;
            return;
        }
        push(i, l, r);
        ll m = (l+r)>>1;
        update(i<<1, l, m, s, e, v);
        update(i<<1|1, m+1, r, s, e, v);
        seg[i] = merge(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll s, ll e, ll v) {
        update(1, 0, n-1, s, e, v);
    }
    Node query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return {0, 0, 0, 0};
        if (s<=l && r<=e) return seg[i];
        push(i, l, r);
        ll m = (l+r)>>1;
        return merge(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    ll query(ll s, ll e) {
        return query(1, 0, n-1, s, e).g;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    SEG seg(arr);
    ll q; cin>>q;
    while (q--) {
        ll a, b, c; cin>>a>>b>>c;
        if (a) {
            seg.update(b-1, c-1, a);
        }
        else {
            cout<<seg.query(b-1, c-1)<<endl;
        }
    }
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
