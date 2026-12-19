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
    ll n;
    vl sz, par;
    UF(ll n) : n(n), sz(n, 1), par(n) {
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
};

void solve(ll tc) {
    ll i, j;
    // 제2스털링 수
    // S(n, k) : n개의 원소를 k개의 집합으로 분할하는 경우의 수
    // S(n, 1) = S(n, n) = 1
    // S(n, k) = S(n-1, k-1) + kS(n-1, k)
    ll n, m; cin>>n>>m;
    vvl S(n+1, vl(n+1));
    S[1][1] = 1;
    for (i=2;i<=n;i++) {
        S[i][1] = S[i][i] = 1;
        for (j=2;j<i;j++)
            S[i][j] = (S[i-1][j-1] + j*S[i-1][j]) % MOD;
    }
    vl B(n+1);
    for (i=0;i<=n;i++)
        for (j=0;j<=i;j++)
            B[i] = (B[i] + S[i][j]) % MOD;
    UF uf(n+1);
    while (m--) {
        ll u, v; cin>>u>>v;
        if (!uf.same(u, v))
            n--;
        uf.join(u, v);
        cout<<B[n]<<endl;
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
