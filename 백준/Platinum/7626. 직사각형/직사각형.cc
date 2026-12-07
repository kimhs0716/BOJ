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
    vl arr, len, cover;
    SEG(vl &comp) : n(comp.size()-1), arr(comp), len(n<<2), cover(n<<2) {}
    void update(ll i, ll l, ll r, ll s, ll e, ll val) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            cover[i] += val;
        }
        else {
            ll m=l+r>>1;
            if (s<=m) update(i<<1, l, m, s, e, val);
            if (m+1<=e) update(i<<1|1, m+1, r, s, e, val);
        }
        if (cover[i]) len[i] = arr[r+1]-arr[l];
        else {
            len[i] = (l==r) ? 0 : len[i<<1] + len[i<<1|1];
        }
    }
    void update(ll s, ll e, ll val) {
        update(1, 0, n-1, s, e, val);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    ll ans = 0;
    map<ll, pair<vp, vp>> queries;
    vl comp;
    while (n--) {
        ll a, b, c, d; cin>>a>>c>>b>>d;
        queries[a].first.push_back({b, d});
        queries[c].second.push_back({b, d});
        comp.push_back(b);
        comp.push_back(d);
    }
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    for (auto &[x, p] : queries) {
        for (auto &[y1, y2] : p.first) {
            y1 = lower_bound(comp.begin(), comp.end(), y1) - comp.begin();
            y2 = lower_bound(comp.begin(), comp.end(), y2) - comp.begin();
        }
        for (auto &[y1, y2] : p.second) {
            y1 = lower_bound(comp.begin(), comp.end(), y1) - comp.begin();
            y2 = lower_bound(comp.begin(), comp.end(), y2) - comp.begin();
        }
    }
    SEG seg(comp);
    ll prev_x = queries.begin()->first;
    for (auto &[x, p] : queries) {
        auto &[in, out] = p;
        ans += (x-prev_x) * seg.len[1];
        for (auto [y1, y2] : in) seg.update(y1, y2-1, 1);
        for (auto [y1, y2] : out) seg.update(y1, y2-1, -1);
        prev_x = x;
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
