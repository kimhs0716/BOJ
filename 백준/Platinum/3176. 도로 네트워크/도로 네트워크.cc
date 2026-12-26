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

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vvp adj(n);
    for (i=0;i<n-1;i++) {
        ll u, v, w; cin>>u>>v>>w;
        --u; --v;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vl dep(n);
    vvl anc(17, vl(n)), mn(17, vl(n)), mx(17, vl(n));
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        for (auto [v, w] : adj[u]) {
            if (v==p) continue;
            anc[0][v] = u;
            mn[0][v] = w;
            mx[0][v] = w;
            dep[v] = dep[u]+1;
            dfs(v, u);
        }
    };
    dfs(0, -1);
    for (i=1;i<17;i++) {
        for (ll u=0;u<n;u++) {
            anc[i][u] = anc[i-1][anc[i-1][u]];
            mn[i][u] = min(mn[i-1][u], mn[i-1][anc[i-1][u]]);
            mx[i][u] = max(mx[i-1][u], mx[i-1][anc[i-1][u]]);
        }
    }
    auto query = [&](ll u, ll v) {
        ll rmx = 0;
        ll rmn = INF;
        if (dep[u]<dep[v]) swap(u, v);
        ll diff = dep[u]-dep[v];
        for (ll i=0;i<17;i++) {
            if (diff&1) {
                rmx = max(rmx, mx[i][u]);
                rmn = min(rmn, mn[i][u]);
                u = anc[i][u];
            }
            diff >>= 1;
            if (!diff) break;
        }
        if (u == v) return pll{rmn, rmx};
        for (ll i=16;i>=0;i--) {
            if (anc[i][u] != anc[i][v]) {
                rmx = max({rmx, mx[i][u], mx[i][v]});
                rmn = min({rmn, mn[i][u], mn[i][v]});
                u = anc[i][u];
                v = anc[i][v];
            }
        }
        rmx = max({rmx, mx[0][u], mx[0][v]});
        rmn = min({rmn, mn[0][u], mn[0][v]});
        return pll{rmn, rmx};
    };
    ll q; cin>>q;
    while (q--) {
        ll u, v; cin>>u>>v;
        auto [rmn, rmx] = query(u-1, v-1);
        cout<<rmn<<' '<<rmx<<endl;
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
