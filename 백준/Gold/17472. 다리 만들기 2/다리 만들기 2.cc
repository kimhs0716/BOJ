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
    ll r, c; cin>>r>>c;
    ll dr[] = {0, 1, 0, -1};
    ll dc[] = {1, 0, -1, 0};
    vvl arr(r, vl(c));
    for (auto &v : arr)
        for (ll &x : v) cin>>x;
    ll id = 2;
    for (i=0;i<r;i++) {
        for (j=0;j<c;j++) {
            if (arr[i][j] == 1) {
                arr[i][j] = id;
                queue<pll> q;
                q.push({i, j});
                while (q.size()) {
                    auto [rr, cc] = q.front();
                    q.pop();
                    for (ll d=0;d<4;d++) {
                        ll nr = rr+dr[d];
                        ll nc = cc+dc[d];
                        if (nr<0 || nr>=r) continue;
                        if (nc<0 || nc>=c) continue;
                        if (arr[nr][nc] != 1) continue;
                        arr[nr][nc] = id;
                        q.push({nr, nc});
                    }
                }
                id++;
            }
        }
    }
    // for (auto &v : arr) cout<<v<<endl;
    vector<tlll> edges;
    for (i=0;i<r;i++) {
        ll len = 1;
        ll p = 0;
        for (j=0;j<c;j++) {
            if (arr[i][j]==0) len++;
            else {
                if (len) {
                    if (p!=0 && p!=arr[i][j] && len-1>=2) edges.push_back({len-1, p, arr[i][j]});
                    p = arr[i][j];
                    len = 1;
                }
            }
        }
    }
    for (i=0;i<c;i++) {
        ll len = 1;
        ll p = 0;
        for (j=0;j<r;j++) {
            if (arr[j][i]==0) len++;
            else {
                if (len) {
                    if (p!=0 && p!=arr[j][i] && len-1>=2) edges.push_back({len-1, p, arr[j][i]});
                    p = arr[j][i];
                    len = 1;
                }
            }
        }
    }
    // for (auto [w, u, v] : edges)
    //     cout<<w<<' '<<u<<' '<<v<<endl;
    sort(edges.begin(), edges.end());
    UF uf(id);
    ll ans = 0;
    for (auto [w, u, v] : edges) {
        if (uf.same(u, v)) continue;
        ans += w;
        uf.join(u, v);
    }
    uf.join(0, 2);
    for (i=3;i<id;i++)
        if (!uf.same(0, i)) {
            cout<<"-1\n";
            return;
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
