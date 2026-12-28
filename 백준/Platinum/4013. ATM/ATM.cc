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

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vvl adj(n);
    vp edges(m);
    for (auto &[u, v] : edges) {
        cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
    }
    vl arr(n); cin>>arr;
    ll s, p; cin>>s>>p;
    --s;
    set<ll> dst;
    while (p--) {
        ll x; cin>>x;
        dst.insert(x-1);
    }
    vl num(n), low(n);
    vvl scc;
    vl sn(n);
    vl st, vis(n);
    ll t = 0;
    function<void(ll)> dfs = [&](ll u) {
        st.push_back(u);
        vis[u] = 1;
        num[u] = t;
        low[u] = t++;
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
            vl res;
            while (true) {
                ll x = st.back();
                st.pop_back();
                vis[x] = 2;
                sn[x] = scc.size();
                res.push_back(x);
                if (x == u) break;
            }
            scc.push_back(res);
        }
    };
    for (i=0;i<n;i++) {
        if (vis[i]==0)
            dfs(i);
    }
    // cout<<sn<<endl;
    vl dag_dst(scc.size());
    vector<set<ll>> dag(scc.size());
    vector<set<ll>> rev(scc.size());
    vl sum(scc.size()), dp(scc.size(), -1);
    for (auto [u, v] : edges) {
        if (sn[u] == sn[v]) continue;
        dag[sn[u]].insert(sn[v]);
        rev[sn[v]].insert(sn[u]);
    }
    queue<ll> q;
    vl ok(scc.size());
    for (i=0;i<n;i++) {
        sum[sn[i]] += arr[i];
        if (dst.count(i)) {
            q.push(sn[i]);
            ok[sn[i]] = 1;
        }
    }
    vis.clear();
    vis.resize(scc.size());
    while (q.size()) {
        ll u = q.front();
        q.pop();
        for (ll v : rev[u]) {
            ok[v] = 1;
            if (vis[v]) continue;
            vis[v] = 1;
            q.push(v);
        }
    }
    // cout<<ok<<endl;
    function<ll(ll)> dfs2 = [&](ll u) {
        if (dp[u] != -1) return dp[u];
        dp[u] = sum[u];
        ll mx = 0;
        for (ll v : dag[u]) {
            if (!ok[v]) continue;
            mx = max(mx, dfs2(v));
        }
        dp[u] += mx;
        return dp[u];
    };
    cout<<dfs2(sn[s])<<endl;
    // cout<<dp<<endl;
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
