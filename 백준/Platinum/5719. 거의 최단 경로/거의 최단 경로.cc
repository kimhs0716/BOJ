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
    auto dijk = [](ll s, vvp &adj) {
        ll n = adj.size();
        vl dist(n, INF);
        dist[s] = 0;
        priority_queue<pll, vp, greater<>> pq;
        pq.push({0, s});
        while (pq.size()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (dist[u] != d) continue;
            for (auto [v, w] : adj[u]) {
                if (dist[v] > d+w) {
                    dist[v] = d+w;
                    pq.push({dist[v], v});
                }
            }
        }
        return dist;
    };
    while (true) {
        ll n, m; cin>>n>>m;
        if (n==0) break;
        ll s, e; cin>>s>>e;
        vvp adj(n), rev(n);
        vector<tlll> edges(m);
        for (auto &[u, v, w] : edges) {
            cin>>u>>v>>w;
            adj[u].push_back({v, w});
            rev[v].push_back({u, w});
        }
        vl distS = dijk(s, adj);
        vl distE = dijk(e, rev);
        vvp real(n);
        for (auto [u, v, w] : edges) {
            if (distS[u]+w+distE[v] == distS[e]) continue;
            real[u].push_back({v, w});
        }
        vl dist = dijk(s, real);
        if (dist[e] == INF) dist[e] = -1;
        cout<<dist[e]<<endl;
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
