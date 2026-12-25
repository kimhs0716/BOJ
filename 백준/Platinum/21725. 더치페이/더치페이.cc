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

struct UF {
    vl par, sz, dist, base;
    UF(ll n) : par(n), sz(n, 1), dist(n), base(n) {
        iota(par.begin(), par.end(), 0);
    }
    pll find(ll x) {
        if (x==par[x]) return {x, 0};
        auto [r, d] = find(par[x]);
        par[x] = r;
        dist[x] += d;
        return {r, dist[x]};
    }
    // A[x] - A[y] = w
    // ret = has_contradiction
    void join(ll x, ll y) {
        auto [rx, dx] = find(x);
        auto [ry, dy] = find(y);
        if (rx == ry) return;
        if (sz[rx] < sz[ry]) {
            swap(rx, ry);
            swap(dx, dy);
        }
        ll diff = base[ry] - base[rx];
        sz[rx] += sz[ry];
        par[ry] = rx;
        dist[ry] += diff;
    }
    bool same(ll x, ll y) {
        auto [rx, dx] = find(x);
        auto [ry, dy] = find(y);
        return rx == ry;
    }
    ll query(ll x) {
        auto [r, d] = find(x);
        return base[r] + d;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vp paid(n);
    for (i=0;i<n;i++) paid[i].second = i;
    UF uf(n);
    while (m--) {
        ll a, b, c; cin>>a>>b>>c;
        if (a==1) {
            uf.join(b-1, c-1);
        }
        else {
            auto [r, d] = uf.find(b-1);
            uf.base[r] += c/uf.sz[r];
            paid[b-1].first += c;
        }
    }
    for (i=0;i<n;i++) {
        auto [r, d] = uf.find(i);
        paid[i].first -= (uf.base[r]+d);
        // cout<<paid[i].first<<endl;
    }
    sort(paid.begin(), paid.end());
    vector<tlll> ans;
    for (i=0;i<n-1;i++) {
        auto [c, u] = paid[i];
        if (!c) continue;
        ans.push_back({u, paid[i+1].second, -c});
        paid[i+1].first += c;
    }
    cout<<ans.size()<<endl;
    for (auto [u, v, c] : ans) {
        if (c<0) swap(u, v);
        cout<<u+1<<' '<<v+1<<' '<<abs(c)<<endl;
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
