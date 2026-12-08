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
    vl sum, cnt;
    SEG(ll n) : n(n), sum(n<<2), cnt(n<<2) {}
    ll merge(ll a, ll b) {
        return (a+b)%MOD;
    }
    void update(ll i, ll l, ll r, ll tar, ll val) {
        if (l==r) {
            sum[i] = merge(sum[i], val);
            cnt[i]++;
            return;
        }
        ll m = (l+r)>>1;
        if (tar <= m) update(i<<1, l, m, tar, val);
        else update(i<<1|1, m+1, r, tar, val);
        sum[i] = merge(sum[i<<1], sum[i<<1|1]);
        cnt[i] = merge(cnt[i<<1], cnt[i<<1|1]);
    }
    void update(ll tar, ll val) {
        update(1, 0, n-1, tar, val);
    }
    ll get_sum(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return sum[i];
        ll m = (l+r)>>1;
        return merge(
            get_sum(i<<1, l, m, s, e),
            get_sum(i<<1|1, m+1, r, s, e)
        );
    }
    ll get_sum(ll s, ll e) {
        if (e<s) return 0;
        return get_sum(1, 0, n-1, s, e);
    }
    ll get_cnt(ll i, ll l, ll r, ll s, ll e) {
        if (r<s || e<l) return 0;
        if (s<=l && r<=e) return cnt[i];
        ll m = (l+r)>>1;
        return merge(
            get_cnt(i<<1, l, m, s, e),
            get_cnt(i<<1|1, m+1, r, s, e)
        );
    }
    ll get_cnt(ll s, ll e) {
        if (e<s) return 0;
        return get_cnt(1, 0, n-1, s, e);
    }
};

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    ll ans = 1;
    SEG seg(200001);
    ll sum = 0;
    for (i=0;i<n;i++) {
        ll x; cin>>x;
        ll a = seg.get_cnt(0, x-1);
        ll b = i-a;
        ll l = seg.get_sum(0, x-1);
        ll r = (sum - l + MOD) % MOD;
        // cout<<a<<' '<<b<<' '<<l<<' '<<r<<endl;
        if (i) ans = ans * ((r-l+(a-b+MOD)*x+MOD)%MOD) % MOD;
        sum += x;
        seg.update(x, x);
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
