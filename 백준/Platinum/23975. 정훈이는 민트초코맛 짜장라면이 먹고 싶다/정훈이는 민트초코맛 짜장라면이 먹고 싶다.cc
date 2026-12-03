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

struct UF {
    ll n;
    vl par;
    UF(ll n) : n(n), par(n) {
        iota(par.begin(), par.end(), 0);
    }
    ll find(ll x) {
        return x==par[x] ? x : (par[x] = find(par[x]));
    }
    void join(ll x, ll y) {
        x = find(x);
        y = find(y);
        if (x==y) return;
        par[y] = x;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m, q; cin>>n>>m>>q;
    vl arr(n); cin>>arr;
    vvp adj(n+1);
    for (i=0;i<m;i++) {
        ll u, v, w; cin>>u>>v>>w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vl dist(n+1, INF), prev(n+1, 0);
    dist[1] = 0;
    priority_queue<pll> pq;
    pq.push({0, 1});
    while (pq.size()) {
        auto [d, u] = pq.top();
        pq.pop();
        d = -d;
        if (dist[u] != d) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > d+w) {
                dist[v] = d+w;
                prev[v] = u;
                pq.push({-(d+w), v});
            }
            if (dist[v] == d+w)
                prev[v] = max(prev[v], u);
        }
    }
    // cout<<dist<<endl;
    // cout<<prev<<endl;
    UF uf(n+1);
    for (i=1;i<=n;i++) {
        if (arr[i-1]==0) uf.join(prev[i], i);
    }
    while (q--) {
        ll x; cin>>x;
        if (dist[x]==INF || uf.find(x)==0) {
            cout<<"-1\n";
            continue;
        }
        cout<<uf.find(x)<<endl;
        if (--arr[uf.find(x)-1] == 0)
            uf.join(prev[uf.find(x)], uf.find(x));
        // cout<<arr<<endl;
        // for (i=1;i<=n;i++) cout<<uf.find(i)<<' '; cout<<endl;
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
