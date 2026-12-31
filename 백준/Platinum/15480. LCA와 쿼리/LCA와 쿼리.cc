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
    ll n; cin>>n;
    vvl adj(n);
    for (i=0;i<n-1;i++) {
        ll u, v; cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vvl anc(17, vl(n));
    vl dep(n);
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        for (ll v : adj[u]) {
            if (v==p) continue;
            anc[0][v] = u;
            dep[v] = dep[u]+1;
            dfs(v, u);
        }
    };
    dfs(0, -1);
    for (i=1;i<17;i++)
        for (ll u=0;u<n;u++)
            anc[i][u] = anc[i-1][anc[i-1][u]];
    auto lca = [&](ll u, ll v) {
        if (dep[u] < dep[v]) swap(u, v);
        ll diff = dep[u] - dep[v];
        for (ll i=0;i<17;i++) {
            if (diff&1) u = anc[i][u];
            diff >>= 1;
        }
        if (u == v) return u;
        for (ll i=16;i>=0;i--) {
            if (anc[i][u] != anc[i][v]) {
                u = anc[i][u];
                v = anc[i][v];
            }
        }
        return anc[0][u];
    };
    ll q; cin>>q;
    while (q--) {
        ll r, u, v;
        cin>>r>>u>>v;
        --r; --u; --v;
        ll uv = lca(u, v);
        ll ru = lca(r, u);
        ll rv = lca(r, v);
        if (ru == u) { // r이 u의 자손
            if (uv == u)  // v도 u의 자손
                cout<<rv+1<<endl;
            else cout<<u+1<<endl;
        }
        else if (rv == v) { // r이 v의 자손
            if (uv == v) // u도 v의 자손
                cout<<ru+1<<endl;
            else cout<<v+1<<endl;
        }
        else if (ru == rv) { // u-v 경로에서 r과 가장 가까운 정점은 uv임
            cout<<uv+1<<endl;
        }
        else if (rv == uv) { // u-v 경로에서 r과 가장 가까운 정점은 u-uv 경로 위에 있음
            cout<<ru+1<<endl;
        }
        else { // u-v 경로에서 r과 가장 가까운 정점은 uv-v 경로 위에 있음
            cout<<rv+1<<endl;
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
