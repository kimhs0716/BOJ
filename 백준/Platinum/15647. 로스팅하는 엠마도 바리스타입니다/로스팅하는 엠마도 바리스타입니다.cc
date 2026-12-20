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
    vl sz(n), dist(n);
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        sz[u] = 1;
        for (auto [v, w] : adj[u]) {
            if (v==p) continue;
            dist[v] = dist[u]+w;
            dfs(v, u);
            sz[u] += sz[v];
        }
    };
    dfs(0, -1);
    // cout<<sz<<endl;
    // cout<<dist<<endl;
    vl ans(n, INF);
    ans[0] = accumulate(dist.begin(), dist.end(), 0LL);
    function<void(ll, ll)> dfs2 = [&](ll u, ll p) {
        for (auto [v, w] : adj[u]) {
            if (v==p) continue;
            ans[v] = ans[u] + w * (n-2*sz[v]);
            dfs2(v, u);
        }
    };
    dfs2(0, -1);
    for (auto x : ans) cout<<x<<endl; cout<<endl;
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
