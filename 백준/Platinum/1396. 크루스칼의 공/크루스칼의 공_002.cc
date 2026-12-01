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
    ll n, m; cin>>n>>m;
    vector<tlll> edges(m);
    for (auto &[w, u, v] : edges) {
        cin>>u>>v>>w;
        --u; --v;
    }
    sort(edges.begin(), edges.end());
    ll q; cin>>q;
    vp query(q);
    for (i=0;i<q;i++) {
        ll u, v; cin>>u>>v;
        query[i] = {u-1, v-1};
    }
    vector<vector<tlll>> mid(m);
    vl l(q, -1), r(q, m-1), res(q);
    UF uf(n);
    while (true) {
        ll mx = -1;
        for (i=0;i<q;i++) {
            if (l[i]+1 < r[i]) {
                ll mi = (l[i]+r[i])>>1;
                auto [x, y] = query[i];
                mid[mi].push_back({i, x, y});
                mx = max(mx, mi);
            }
        }
        if (mx == -1) break;
        uf.clear();
        fill(res.begin(), res.end(), 0);
        for (i=0;i<=mx;i++) {
            auto [w, u, v] = edges[i];
            uf.join(u, v);
            while (mid[i].size()) {
                auto [idx, x, y] = mid[i].back();
                mid[i].pop_back();
                res[idx] = uf.same(x, y);
            }
        }
        for (i=0;i<q;i++) {
            if (l[i]+1 < r[i]) {
                if (res[i]) r[i] = (l[i]+r[i])>>1;
                else l[i] = (l[i]+r[i])>>1;
            }
        }
    }
    vl cnt(q);
    vvl rev(m);
    for (i=0;i<q;i++) {
        rev[r[i]].push_back(i);
    }
    uf.clear();
    for (i=0;i<m;i++) {
        auto [w, u, v] = edges[i];
        uf.join(u, v);
        for (ll idx : rev[i]) {
            cnt[idx] = uf.sz[uf.find(query[idx].first)];
        }
    }
    for (i=0;i<q;i++) {
        if (!uf.same(query[i].first, query[i].second)) cout<<"-1\n";
        else cout<<edges[r[i]][0]<<' '<<cnt[i]<<endl;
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
