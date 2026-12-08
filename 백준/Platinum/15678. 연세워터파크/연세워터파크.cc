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

struct SEG {
    ll n;
    vl seg;
    SEG(ll n) : n(n), seg(n<<2, -INF) {}
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            seg[i] = val;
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
    ll query(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return -INF;
        if (s<=l && r<=e) return seg[i];
        ll m = (l+r)>>1;
        return max(
            query(i<<1, l, m, s, e),
            query(i<<1|1, m+1, r, s, e)
        );
    }
    ll query(ll s, ll e) {
        if (e<s) return -INF;
        return query(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    // 놀라운 사실: 그냥 왼쪽 -> 오른쪽으로 이동하는 것만 고려해도 된다 ㅇㅇ
    ll n, d; cin>>n>>d;
    vl arr(n); cin>>arr;
    vl dp(arr);
    SEG seg(n); // max seg
    for (i=0;i<n;i++) {
        ll &t = dp[i];
        t = max(t, seg.query(max(0LL, i-d), i-1)+arr[i]);
        seg.update(i, t);
        // for (j=0;j<n;j++) cout<<seg.query(j, j)<<' '; cout<<endl;
    }
    // cout<<dp<<endl;
    cout<<*max_element(dp.begin(), dp.end())<<endl;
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
