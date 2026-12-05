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
    vp seg;
    SEG(ll n) : n(n), seg(n<<2, {0, -1}) {}
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] = {val, l};
            return;
        }
        ll m = (l+r)>>1;
        if (tar <= m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        seg[i] = max(seg[i<<1], seg[i<<1|1]);
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
    pll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return {0, -1};
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return max(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    pll query(ll s, ll e) {
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vector<tlll> arr(n);
    vl comp;
    i = 0;
    for (auto &[a, b, idx] : arr) {
        cin>>a>>b;
        comp.push_back(a);
        idx = i++;
    }
    auto cmp = [](auto &a, auto &b) {
        return a[1] < b[1];
    };
    sort(arr.begin(), arr.end(), cmp);
    sort(comp.begin(), comp.end());
    // cout<<comp<<endl;
    for (auto &[a, b, idx] : arr) {
        a = lower_bound(comp.begin(), comp.end(), a) - comp.begin();
        // cout<<a<<' '<<b<<' '<<idx<<endl;
    }
    SEG seg(comp.size());
    vl prev(n, -1);
    for (auto [a, b, _] : arr) {
        auto [mx, idx] = seg.query(0, a);
        prev[a] = idx;
        seg.update(a, mx+1);
    }
    // cout<<prev<<endl;
    vl used(n);
    auto [mx, idx] = seg.seg[1];
    while (idx != -1) {
        // cout<<idx<<endl;
        used[idx] = 1;
        idx = prev[idx];
    }
    cout<<n-mx<<endl;
    for (i=0;i<n;i++)
        if (used[i]==0)
            cout<<comp[i]<<endl;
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
