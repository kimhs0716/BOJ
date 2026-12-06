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
    ll n, m; cin>>n>>m;
    vvl adj(2*n);
    while (m--) {
        ll u, v; cin>>u>>v;
        u = (abs(u)-1)<<1 | (u<0);
        v = (abs(v)-1)<<1 | (v<0);
        adj[u^1].push_back(v);
        adj[v^1].push_back(u);
    }
    vl num(2*n), low(2*n), st, vis(2*n), scc(2*n);
    ll t = 0, id = 0;
    function<void(ll)> dfs = [&](ll u) {
        st.push_back(u);
        vis[u] = 1;
        low[u] = t;
        num[u] = t++;
        for (ll v : adj[u]) {
            if (vis[v] == 0) {
                dfs(v);
                low[u] = min(low[u], low[v]);
            }
            else if (vis[v] == 1)
                low[u] = min(low[u], num[v]);
        }
        if (low[u] == num[u]) {
            while (st.back() != u) {
                ll v = st.back();
                st.pop_back();
                vis[v] = 2;
                scc[v] = id;
            }
            st.pop_back();
            vis[u] = 2;
            scc[u] = id++;
        }
    };
    for (i=0;i<2*n;i++)
        if (vis[i]==0)
            dfs(i);
    // for (i=0;i<2*n;i++) cout<<scc[i]<<' '; cout<<endl;
    for (i=0;i<n;i++) {
        if (scc[i<<1] == scc[i<<1|1]) {
            cout<<0<<endl;
            return;
        }
    }
    cout<<1<<endl;
    for (i=0;i<n;i++)
        cout<<(scc[i<<1]<scc[i<<1|1])<<' ';
    cout<<endl<<endl;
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
