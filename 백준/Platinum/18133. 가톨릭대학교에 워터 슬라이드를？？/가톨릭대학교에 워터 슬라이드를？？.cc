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

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vvl adj(n);
    while (m--) {
        ll u, v; cin>>u>>v;
        adj[u-1].push_back(v-1);
    }
    vl num(n), low(n), vis(n), scc(n), st;
    ll t = 0, id = 0;
    function<void(ll)> dfs = [&](ll u) {
        num[u] = low[u] = t++;
        vis[u] = 1;
        st.push_back(u);
        for (ll v : adj[u]) {
            if (vis[v] == 0) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            }
            else if (vis[v] == 1) {
                low[u] = min(low[u], num[v]);
            }
        }
        if (low[u] == num[u]) {
            while (true) {
                ll x = st.back();
                st.pop_back();
                vis[x] = 2;
                scc[x] = id;
                if (x == u) break;
            }
            id++;
        }
    };
    for (i=0;i<n;i++)
        if (vis[i]==0) dfs(i);
    // cout<<scc<<endl;
    vector<unordered_set<ll>> dag(id);
    for (i=0;i<n;i++) {
        for (ll v : adj[i]) {
            if (scc[i] == scc[v]) continue;
            dag[scc[v]].insert(scc[i]);
        }
    }
    ll ans = 0;
    for (i=0;i<id;i++) {
        if (dag[i].empty())
            ans++;
        // cout<<i<<": ";
        // for (auto x : dag[i]) cout<<x<<' ';
        // cout<<endl;
    }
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
