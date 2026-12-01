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
    vl par, sz;
    UF(ll n) : n(n), par(n), sz(n, 1) {
        iota(par.begin(), par.end(), 0);
    }
    ll find(ll x) {
        return x==par[x] ? x : (par[x] = find(par[x]));
    }
    void join(ll x, ll y) {
        x = find(x);
        y = find(y);
        if (x==y) return;
        if (sz[x] < sz[y]) swap(x, y);
        sz[x] += sz[y];
        par[y] = x;
    }
    bool same(ll x, ll y) {
        return find(x) == find(y);
    }
    void clear() {
        fill(sz.begin(), sz.end(), 1LL);
        iota(par.begin(), par.end(), 0);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m, k, q; cin>>n>>m>>k>>q;
    vvp adj(n);
    while (m--) {
        ll u, v, w;
        cin>>u>>v>>w;
        --u; --v;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    priority_queue<pll, vp, greater<>> pq;
    vl dist(n, INF);
    vp node(n);
    while (k--) {
        ll x; cin>>x;
        dist[x-1] = 0;
        pq.push({0, x-1});
    }
    while (pq.size()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (dist[u] != d) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > d+w) {
                dist[v] = d+w;
                pq.push({d+w, v});
            }
        }
    }
    for (i=0;i<n;i++) node[i] = {dist[i], i};
    sort(node.rbegin(), node.rend());
    // for (auto [d, u] : node)
    //     cout<<u<<": "<<d<<endl;
    vp query(q);
    for (auto &[u, v] : query) {
        cin>>u>>v;
        --u; --v;
    }
    UF uf(n);
    vl l(q, -1), r(q, n-1);
    vvl rev(n);
    vl ans(q);
    while (true) {
        ll mx = -1;
        for (i=0;i<q;i++) {
            // cout<<i<<": "<<l[i]<<' '<<((l[i]+r[i])>>1)<<' '<<r[i]<<endl;
            if (l[i]+1 >= r[i]) continue;
            ll mi = (l[i]+r[i])>>1;
            mx = max(mx, mi);
            rev[mi].push_back(i);
        }
        if (mx == -1) break;
        uf.clear();
        for (i=0;i<=mx;i++) {
            auto [d, u] = node[i];
            for (auto [v, w] : adj[u]) {
                if (dist[v] >= d) uf.join(u, v);
            }
            // for (j=0;j<n;j++)
            //     cout<<uf.find(j)<<' ';
            // cout<<endl;
            while (rev[i].size()) {
                ll idx = rev[i].back();
                rev[i].pop_back();
                auto [x, y] = query[idx];
                if (uf.same(x, y)) r[idx] = i;
                else l[idx] = i;
            }
        }
    }
    for (i=0;i<q;i++) {
        cout<<node[r[i]].first<<endl;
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
