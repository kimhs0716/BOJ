#include <bits/stdc++.h>

#include <utility>
#pragma GCC optimize ("O3,unroll-loops")
#pragma GCC target ("avx,avx2,fma")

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

// constexpr ll MOD = 1e9+7;
constexpr ll MOD = 998'244'353;
constexpr ll INF = 1e18;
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
        return par[x]==x ? x : (par[x] = find(par[x]));
    }
    void join(ll x, ll y) {
        x = find(x);
        y = find(y);
        if (x==y) return;
        if (sz[x]<sz[y]) swap(x, y);
        sz[x] += sz[y];
        par[y] = x;
    }
    bool same(ll x, ll y) {
        return find(x)==find(y);
    }
};

void solve(ll tc){
    ll i, j;
    ll n, m; cin>>n>>m;
    UF uf(n);
    vector<array<ll, 4>> edges(m);
    i = 0;
    for (auto &[u, v, w, idx] : edges) {
        cin>>u>>v>>w;
        --u; --v;
        idx = i++;
    }
    sort(edges.begin(), edges.end(), [](const array<ll, 4> a, const array<ll, 4> b) {
        return a[2]<b[2];
    });
    cout<<"NO\n";
    ll mst = 0;
    for (i=0;i<m;i++) {
        auto [u, v, w, idx] = edges[i];
        if (uf.same(u, v)) continue;
        mst += w;
        uf.join(u, v);
        if (uf.sz[uf.find(0)]==n) break;
    }
    ll t = i==m ? edges[i-1][2] : edges[i][2];
    while (i<m && edges[i][2]==t) i++;
    UF uf2(n);
    ll mst2 = 0;
    vl ans;
    for (i--;i>=0;i--) {
        auto [u, v, w, idx] = edges[i];
        if (uf2.same(u, v)) continue;
        ans.push_back(idx+1);
        mst2 += w;
        uf2.join(u, v);
        if (uf2.sz[uf2.find(0)]==n) break;
    }
    // cout<<mst<<' '<<mst2<<endl;
    if (mst2==mst) {
        cout<<"NO\n";
        return;
    }
    cout<<"YES\n";
    for (auto x : ans) cout<<x<<endl;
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
