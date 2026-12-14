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
    vvl seg;
    SEG(vl &a) : n(a.size()), seg(n<<2) {
        init(1, 0, n-1, a);
    }
    void init(ll i, ll l, ll r, vl &a) {
        if (l==r) {
            seg[i].push_back(a[l]);
            return;
        }
        ll m = (l+r)>>1;
        init(i<<1, l, m, a);
        init(i<<1|1, m+1, r, a);
        merge(
            seg[i<<1].begin(), seg[i<<1].end(),
            seg[i<<1|1].begin(), seg[i<<1|1].end(),
            back_inserter(seg[i])
        );
    }
    ll query(ll i, ll l, ll r, ll s, ll e, ll t) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return upper_bound(seg[i].begin(), seg[i].end(), t) - seg[i].begin();
        ll m = (l+r)>>1;
        return query(i<<1, l, m, s, e, t) + query(i<<1|1, m+1, r, s, e, t);
    }
    ll query(ll s, ll e, ll t) {
        return query(1, 0, n-1, s, e, t);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n, m, k; cin>>n>>m>>k;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    vvl adj(n);
    for (i=0;i<n-1;i++) {
        ll u, v; cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vl in(n), out(n);
    ll time = 0;
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        in[u] = time++;
        for (ll v : adj[u]) {
            if (v==p) continue;
            dfs(v, u);
        }
        out[u] = time-1;
    };
    dfs(0, -1);
    // cout<<in<<endl;
    // cout<<out<<endl;
    vl col(n);
    for (i=0;i<n;i++)
        col[in[i]] = arr[i];
    SEG seg(col);
    ll ans = 0;
    while (m--) {
        ll u, c; cin>>u>>c;
        --u;
        ans += seg.query(in[u], out[u], c);
        ans %= MOD;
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
