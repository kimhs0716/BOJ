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
    vl par, sz, dist;
    UF(ll n) : par(n), sz(n, 1), dist(n) {
        iota(par.begin(), par.end(), 0);
    }
    pll find(ll x) {
        if (x==par[x]) return {x, 0};
        auto [r, d] = find(par[x]);
        par[x] = r;
        dist[x] ^= d;
        return {r, dist[x]};
    }
    // A[x] ^ A[y] = w
    // ret = has_contradiction
    bool join(ll x, ll y, ll w) {
        auto [rx, dx] = find(x);
        auto [ry, dy] = find(y);
        if (rx == ry) {
            return (dx ^ dy) != w;
        }
        if (sz[rx] < sz[ry]) {
            swap(rx, ry);
            swap(dx, dy);
            // w = -w;
        }
        sz[rx] += sz[ry];
        par[ry] = rx;
        dist[ry] = dx ^ dy ^ w;
        return false;
    }
    bool same(ll x, ll y) {
        auto [rx, dx] = find(x);
        auto [ry, dy] = find(y);
        return rx == ry;
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    UF uf1(n+1), uf2(n+1);
    while (m--) {
        ll u, v; cin>>u>>v;
        if (uf2.same(u, 0) || uf2.same(v, 0)) {
            uf2.join(u, v, 0);
        }
        else {
            if (uf1.same(u, v)) {
                auto [ru, du] = uf1.find(u);
                auto [rv, dv] = uf1.find(v);
                if (du == dv) {
                    uf2.join(u, 0, 0);
                    uf2.join(v, 0, 0);
                }
            }
            else {
                uf1.join(u, v, 1);
                uf2.join(u, v, 0);
            }
        }
        cout<<uf2.sz[uf2.find(0).first]-1<<endl;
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
