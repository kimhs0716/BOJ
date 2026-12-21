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

struct SEG {
    ll n;
    vl seg;
    SEG(vl &a) : n(a.size()), seg(n<<2) {
        init(1, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vl &a) {
        if (l==r) {
            seg[i] = a[l];
            return;
        }
        ll m = (l+r)>>1;
        init(i<<1, l, m, a);
        init(i<<1|1, m+1, r, a);
        seg[i] = min(seg[i<<1], seg[i<<1|1]);
    }
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return INF;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return min(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    ll query(ll s, ll e) {
        s = max(0LL, s);
        e = min(n-1, e);
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m, c, d; cin>>n>>m>>c>>d;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    vvl dps(c);
    for (i=0;i<=m;i++)
        dps[i%c].push_back(0);
    dps[0][0] = INF;
    ll ran = d/c;
    for (ll t=0;t<n;t++) {
        // for (auto &v : dps) cout<<v<<endl;
        vector<SEG> segs;
        for (auto &v : dps) {
            segs.emplace_back(v);
        }
        vvl ndps(c);
        for (i=0;i<=m;i++) {
            ndps[i%c].push_back(segs[i%c].query(i/c-ran, i/c+ran)+abs(arr[t]-i));
        }
        swap(dps, ndps);
        dps[0][0] = INF;
    }
    // for (auto &v : dps) cout<<v<<endl;
    ll ans = INF;
    for (auto &v : dps)
        for (ll x : v) ans = min(ans, x);
    cout<<n*m-ans<<endl;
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
