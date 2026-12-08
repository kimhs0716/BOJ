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
    ll n, m, t; cin>>n>>m>>t;
    ll s, g, h; cin>>s>>g>>h;
    --s; --g; --h;
    vector<unordered_map<ll, ll>> adj(n);
    while (m--) {
        ll u, v, w; cin>>u>>v>>w;
        --u; --v;
        adj[u][v] = w;
        adj[v][u] = w;
    }
    vl cand(t); cin>>cand;
    priority_queue<pll, vp, greater<>> pq;
    auto dijk = [&](ll start) {
        vl dist(n, INF);
        dist[start] = 0;
        pq.push({0, start});
        while (pq.size()) {
            auto [d, cur] = pq.top();
            pq.pop();
            if (dist[cur] != d) continue;
            for (auto [nxt, w] : adj[cur]) {
                if (d+w < dist[nxt]) {
                    dist[nxt] = d+w;
                    pq.push({d+w, nxt});
                }
            }
        }
        return dist;
    };
    vl dists = dijk(s);
    vl distg = dijk(g);
    vl disth = dijk(h);
    sort(cand.begin(), cand.end());
    for (auto x : cand) {
        --x;
        bool flag = false;
        if (dists[x] == dists[g] + adj[g][h] + disth[x])
            flag = true;
        if (dists[x] == dists[h] + adj[g][h] + distg[x])
            flag = true;
        if (flag) cout<<x+1<<' ';
    }
    cout<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
