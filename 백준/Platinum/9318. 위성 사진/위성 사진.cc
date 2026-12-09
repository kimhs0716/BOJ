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

constexpr ll MAX = 1000001;
ll cover[MAX<<2], len[MAX<<2];
struct SEG {
    ll n;
    SEG() : n(MAX) {
        fill(cover, cover+MAX, 0);
        fill(len, len+MAX, 0);
    }
    void update(ll i, ll l, ll r, ll s, ll e, ll v) {
        if (r<s || e<l) return;
        if (s<=l && r<=e) {
            cover[i] += v;
        }
        else {
            ll m = (l+r)>>1;
            update(i<<1, l, m, s, e, v);
            update(i<<1|1, m+1, r, s, e, v);
        }
        if (cover[i]) len[i] = r-l+1;
        else {
            len[i] = (l==r) ? 0 : len[i<<1] + len[i<<1|1];
        }
    }
    void update(ll s, ll e, ll v) {
        update(1, 0, n-1, s, e, v);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vector<array<ll, 4>> arr(n);
    vl comp;
    for (auto &[x1, y1, x2, y2] : arr) {
        cin>>x1>>y1>>x2>>y2;
        comp.push_back(x1);
        comp.push_back(x2);
    }
    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    ll mx = comp.size();
    vvp in(mx), out(mx);
    for (auto &[x1, y1, x2, y2] : arr) {
        x1 = lower_bound(comp.begin(), comp.end(), x1) - comp.begin();
        x2 = lower_bound(comp.begin(), comp.end(), x2) - comp.begin();
        in[x1].push_back({y1, y2});
        out[x2].push_back({y1, y2});
    }
    SEG seg;
    ll ans = 0;
    for (i=0;i<mx;i++) {
        if (i>0) ans += len[1] * (comp[i]-comp[i-1]);
        // if (i>0) cout<<comp[i]<<' '<<comp[i-1]<<' '<<seg.len[1]<<endl;
        for (auto [y1, y2] : out[i])
            seg.update(y1, y2-1, -1);
        for (auto [y1, y2] : in[i])
            seg.update(y1, y2-1, 1);
    }
    cout<<ans<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
