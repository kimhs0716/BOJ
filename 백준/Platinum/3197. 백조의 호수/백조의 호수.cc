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
        return par[x]==x ? x : (par[x]=find(par[x]));
    }
    void join(ll x, ll y) {
        x = find(x);
        y = find(y);
        if (x==y) return;
        if (sz[x] < sz[y])
            swap(x, y);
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
    vvl arr(r, vl(c));
    ll l1=-1, l2=-1;
    for (i=0;i<r;i++) {
        string s; cin>>s;
        for (j=0;j<c;j++) {
            arr[i][j] = s[j]=='X';
            if (s[j] == 'L') {
                if (l1 == -1)
                    l1 = c*i+j;
                else l2 = c*i+j;
            }
        }
    }
    queue<pll> q;
    unordered_map<ll, vp> t;
    vvl melt(r, vl(c, -1));
    for (i=0;i<r;i++) {
        for (j=0;j<c;j++) {
            if (arr[i][j] == 0) {
                melt[i][j] = 0;
                q.push({i, j});
                t[0].push_back({i, j});
            }
        }
    }
    ll time = 0;
    ll dr[] = {1, 0, -1, 0};
    ll dc[] = {0, 1, 0, -1};
    while (q.size()) {
        ll sz = q.size();
        time++;
        while (sz--) {
            auto [rr, cc] = q.front();
            q.pop();
            for (i=0;i<4;i++) {
                ll nr = rr+dr[i];
                ll nc = cc+dc[i];
                if (nr<0 || nr>=r) continue;
                if (nc<0 || nc>=c) continue;
                if (melt[nr][nc] != -1) continue;
                melt[nr][nc] = time;
                q.push({nr, nc});
                t[time].push_back({nr, nc});
            }
        }
    }
    // for (auto &v : melt)
    //     cout<<v<<endl;
    ll k = 0;
    UF uf(r*c);
    while (true) {
        for (auto [rr, cc] : t[k]) {
            for (i=0;i<4;i++) {
                ll nr = rr+dr[i];
                ll nc = cc+dc[i];
                if (nr<0 || nr>=r) continue;
                if (nc<0 || nc>=c) continue;
                if (melt[nr][nc] > melt[rr][cc]) continue;
                uf.join(rr*c+cc, nr*c+nc);
            }
        }
        if (uf.same(l1, l2)) break;
        k++;
    }
    cout<<k<<endl;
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
