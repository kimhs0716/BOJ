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
    vvp adj(n);
    while (m--) {
        ll u, v, w; cin>>u>>v>>w;
        adj[u-1].push_back({v-1, w});
    }
    ll x, y, z; cin>>x>>y>>z;
    --x; --y; --z;
    auto djik = [&](ll s, ll t) {
        vl dist(n, INF);
        priority_queue<pll, vp, greater<>> pq;
        dist[s] = 0;
        pq.push({0, s});
        while (pq.size()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (auto [v, w] : adj[u]) {
                if (t==1 && v==y) continue;
                if (dist[v] > d+w) {
                    dist[v] = d+w;
                    pq.push({d+w, v});
                }
            }
        }
        for (auto &d : dist) if (d==INF) d = 0;
        return dist;
    };
    vl d1 = djik(x, 0);
    vl d2 = djik(y, 0);
    vl d3 = djik(x, 1);
    cout<<(d1[y]*d2[z] ? d1[y]+d2[z] : -1)<<endl;
    cout<<(d3[z] ? d3[z] : -1)<<endl;
    // cout<<d1<<endl;
    // cout<<d2<<endl;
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
