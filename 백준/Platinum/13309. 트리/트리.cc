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
    vl seg;
    SEG(ll n) : n(n), seg(n<<2, -INF) {}
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] = val;
            return;
        }
        ll m = (l+r)>>1;
        if (tar <= m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        seg[i] = max(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return -INF;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return max(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    ll query(ll s, ll e) {
        if (e<s) return -INF;
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, q; cin>>n>>q;
    vvl adj(n);
    vl par(n);
    for (i=1;i<n;i++) {
        ll x; cin>>x;
        adj[x-1].push_back(i);
        par[i] = x-1;
    }
    vl dep(n), sz(n), top(n), in(n), out(n);
    function<void(ll)> dfs1 = [&](ll cur) {
        sz[cur] = 1;
        for (ll i=0;i<adj[cur].size();i++) {
            ll nxt = adj[cur][i];
            dep[nxt] = dep[cur]+1;
            dfs1(nxt);
            sz[cur] += sz[nxt];
            if (sz[nxt] > sz[adj[cur][0]])
                swap(adj[cur][0], adj[cur][i]);
        }
    };
    dfs1(0);
    ll time = -1;
    function<void(ll)> dfs2 = [&](ll cur) {
        in[cur] = ++time;
        for (ll nxt : adj[cur]) {
            top[nxt] = nxt==adj[cur][0] ? top[cur] : nxt;
            dfs2(nxt);
        }
        out[cur] = time;
    };
    dfs2(0);
    // cout<<top<<endl;
    SEG seg(n);
    while (q--) {
        ll a, b, c; cin>>a>>b>>c;
        ll u=--a, v=--b;
        ll res = 1;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]])
                swap(u, v);
            res = max(res, seg.query(in[top[u]], in[u]));
            u = par[top[u]];
        }
        if (dep[u] < dep[v])
            swap(u, v);
        res = max(res, seg.query(in[v]+1, in[u]));
        cout<<(res==1 ? "YES" : "NO")<<endl;
        if (c==1) {
            seg.update(in[res==1 ? a : b], INF);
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
