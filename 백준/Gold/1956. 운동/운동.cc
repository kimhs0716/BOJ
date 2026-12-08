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
    vvl dist(n, vl(n, INF));
    vector<tlll> edges;
    edges.reserve(m);
    while (m--) {
        ll u, v, w; cin>>u>>v>>w;
        dist[u-1][v-1] = w;
        edges.push_back({u-1, v-1, w});
    }
    for (i=0;i<n;i++) {
        for (ll u=0;u<n;u++) {
            for (ll v=0;v<n;v++) {
                ll &d = dist[u][v];
                d = min(d, dist[u][i]+dist[i][v]);
            }
        }
    }
    // for (auto &v : dist)
    //     cout<<v<<endl;
    ll ans = INF;
    for (auto [u, v, w] : edges) {
        ans = min(ans, dist[v][u]+w);
    }
    if (ans==INF) ans = -1;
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
