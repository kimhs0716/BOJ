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
    vl par, sz;
    UF(ll n) : par(n), sz(n, 1) {
        iota(par.begin(), par.end(), 0);
    }
    ll find(ll x) {
        return par[x] == x ? x : (par[x] = find(par[x]));
    }
    void join(ll x, ll y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (sz[x] < sz[y]) swap(x, y);
        sz[x] += sz[y];
        par[y] = x;
    }
    bool same(ll x, ll y) {
        return find(x) == find(y);
    }
    ll size(ll x) {
        return sz[find(x)];
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, k; cin>>n>>k;
    vvl arr(n, vl(n, -1));
    vp cand;
    UF uf(k);
    for (i=0;i<k;i++) {
        ll r, c; cin>>r>>c;
        --r; --c;
        cand.push_back({r, c});
        arr[r][c] = i;
    }
    ll dr[] = {0, 1, 0, -1};
    ll dc[] = {1, 0, -1, 0};
    ll ans = 0;
    vp new_cand;
    while (true) {
        for (auto [r, c] : cand) {
            for (i=0;i<4;i++) {
                ll nr = r + dr[i];
                ll nc = c + dc[i];
                if (nr<0 || nr>=n) continue;
                if (nc<0 || nc>=n) continue;
                if (arr[nr][nc] == -1) continue;
                uf.join(arr[r][c], arr[nr][nc]);
            }
        }
        if (uf.size(0) == k) break;
        ans++;
        new_cand.clear();
        for (auto [r, c] : cand) {
            for (i=0;i<4;i++) {
                ll nr = r + dr[i];
                ll nc = c + dc[i];
                if (nr<0 || nr>=n) continue;
                if (nc<0 || nc>=n) continue;
                if (arr[nr][nc] != -1) {
                    uf.join(arr[r][c], arr[nr][nc]);
                }
                else {
                    arr[nr][nc] = arr[r][c];
                    new_cand.push_back({nr, nc});
                }
            }
        }
        swap(cand, new_cand);
    }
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
