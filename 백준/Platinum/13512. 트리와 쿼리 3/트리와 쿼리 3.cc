#include <bits/stdc++.h>

#ifndef KIMHS
#pragma GCC optimize("O3,unroll-loops")
#endif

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
    for (auto &x : arr)
        is>>x;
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
    SEG(ll n) : n(n), seg(n<<2) {}
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] += val;
            return;
        }
        ll m=l+r>>1;
        if (tar<=m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        seg[i] = seg[i<<1] + seg[i<<1|1];
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return query(i<<1, l, m, s, e) + query(i<<1|1, m+1, r, s, e);
    }
    ll query(ll s, ll e) {
        if (e<s) return 0;
        return query(1, 0, n-1, s, e);
    }
    ll kth(ll k) {
        ll i=1, l=0, r=n-1;
        while (l!=r) {
            ll m=l+r>>1;
            if (seg[i<<1] < k) {
                k -= seg[i<<1];
                i = i<<1|1;
                l = m+1;
            }
            else {
                i = i<<1;
                r = m;
            }
        }
        return l;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vvl adj(n);
    for (i=0;i<n-1;i++) {
        ll u, v; cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vl in(n), sz(n, 1), top(n), par(n), pos(n);
    ll t = 0;
    function<void(ll, ll)> dfs1 = [&](ll u, ll p) {
        for (ll v : adj[u]) {
            if (v == p) continue;
            par[v] = u;
            dfs1(v, u);
            sz[u] += sz[v];
        }
        ll mx = -1;
        for (ll i=0;i<adj[u].size();i++) {
            if (adj[u][i] == p) continue;
            if (mx == -1 || sz[adj[u][mx]] < sz[adj[u][i]])
                mx = i;
        }
        if (mx!=-1 && mx!=0) swap(adj[u][0], adj[u][mx]);
    };
    dfs1(0, -1);
    function<void(ll, ll)> dfs2 = [&](ll u, ll p) {
        in[u] = t;
        pos[t++] = u;
        for (ll v : adj[u]) {
            if (v == p) continue;
            top[v] = (v==adj[u][0] ? top[u] : v);
            dfs2(v, u);
        }
    };
    dfs2(0, -1);
    // for (i=0;i<n;i++) {
    //     cout<<i<<": "<<adj[i]<<endl;
    // }
    // cout<<sz<<endl;
    // cout<<in<<endl;
    // cout<<top<<endl;
    SEG seg(n);
    vl arr(n);
    ll q; cin>>q;
    while (q--) {
        ll a, b; cin>>a>>b;
        --b;
        if (a==1) {
            if (arr[b]) {
                seg.update(in[b], -1);
                arr[b] = 0;
            }
            else {
                seg.update(in[b], 1);
                arr[b] = 1;
            }
        }
        else {
            ll ans = -1;
            while (true) {
                ll l = in[top[b]], r = in[b];
                ll cnt = seg.query(l, r);
                if (cnt) {
                    ll k = seg.query(0, l-1) + 1;
                    ans = pos[seg.kth(k)] + 1;
                }
                if (b==0) break;
                b = par[top[b]];
            }
            cout<<ans<<endl;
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
