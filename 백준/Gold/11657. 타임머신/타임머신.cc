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
constexpr ll INF = 2e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vector<tlll> edges(m);
    for (auto &[u, v, w] : edges) {
        cin>>u>>v>>w;
        --u; --v;
    }
    vl dist(n, INF);
    dist[0] = 0;
    for (i=0;i<n;i++) {
        for (auto [u, v, w] : edges) {
            if (dist[u] == INF) continue;
            if (dist[u]+w < dist[v]) {
                dist[v] = dist[u]+w;
            }
        }
    }
    bool cycle = false;
    for (auto [u, v, w] : edges) {
        if (dist[u] == INF) continue;
        if (dist[u]+w < dist[v]) {
            cycle = true;
            break;
        }
    }
    if (cycle) {
        cout<<"-1\n";
        return;
    }
    for (i=1;i<n;i++) {
        if (dist[i] == INF) dist[i] = -1;
        cout<<dist[i]<<endl;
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
