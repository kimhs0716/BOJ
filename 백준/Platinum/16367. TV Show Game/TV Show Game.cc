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
    n <<= 1;
    vvl adj(n);
    while (m--) {
        ll a, b, c;
        char aa, bb, cc;
        cin>>a>>aa>>b>>bb>>c>>cc;
        a = ((a-1)<<1) + (aa=='R');
        b = ((b-1)<<1) + (bb=='R');
        c = ((c-1)<<1) + (cc=='R');
        adj[a^1].push_back(b);
        adj[a^1].push_back(c);
        adj[b^1].push_back(a);
        adj[b^1].push_back(c);
        adj[c^1].push_back(a);
        adj[c^1].push_back(b);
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
    n >>= 1;
    vl ans(n);
    for (i=0;i<n;i++) {
        if (sn[i<<1] == sn[i<<1|1]) {
            cout<<"-1\n";
            return;
        }
        ans[i] = sn[i<<1] < sn[i<<1|1];
    }
    for (auto x : ans) cout<<"RB"[x];
    cout<<endl;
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
