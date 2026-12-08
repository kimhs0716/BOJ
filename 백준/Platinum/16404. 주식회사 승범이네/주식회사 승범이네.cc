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
istream& operator>>(istream &is, vector<T> &arr) {
    for (auto &x: arr) is>>x;
    return is;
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
    ll n;
    vl seg, lazy;
    SEG(ll n) : n(n), seg(n<<2), lazy(n<<2) {}
    void push(ll i, ll l, ll r) {
        if (lazy[i] && l<r) {
            ll m = (l+r)>>1;
            seg[i<<1] += (m-l+1) * lazy[i];
            lazy[i<<1] += lazy[i];
            seg[i<<1|1] += (r-m) * lazy[i];
            lazy[i<<1|1] += lazy[i];
        }
        lazy[i] = 0;
    }
    void update(ll i, ll l, ll r, ll s, ll e, ll val) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            seg[i] += (r-l+1) * val;
            lazy[i] += val;
            return;
        }
        ll m = (l+r)>>1;
        push(i, l, r);
        update(i<<1, l, m, s, e, val);
        update(i<<1|1, m+1, r, s, e, val);
        seg[i] = seg[i<<1] + seg[i<<1|1];
    }
    void update(ll s, ll e, ll val) {
        if (s<0) s = 0;
        if (e>=n) e = n-1;
        if (e<s) return;
        update(1, 0, n-1, s, e, val);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        push(i, l, r);
        return query(i<<1, l, m, s, e) + query(i<<1|1, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        if (s<0) s = 0;
        if (e>=n) e = n-1;
        if (e<s) return 0;
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, q; cin>>n>>q;
    vvl adj(n);
    for (i=0;i<n;i++) {
        ll p; cin>>p;
        --p;
        if (i==0) continue;
        adj[p].push_back(i);
    }
    vl in(n), out(n);
    ll t = -1;
    function<void(ll)> dfs = [&](ll cur) {
        in[cur] = ++t;
        for (ll nxt : adj[cur])
            dfs(nxt);
        out[cur] = t;
    };
    dfs(0);
    // cout<<in<<endl;
    // cout<<out<<endl;
    SEG seg(n);
    while (q--) {
        ll x; cin>>x;
        if (x==1) {
            ll a, b; cin>>a>>b;
            seg.update(in[a-1], out[a-1], b);
        }
        else {
            ll a; cin>>a;
            cout<<seg.query(in[a-1], in[a-1])<<endl;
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
