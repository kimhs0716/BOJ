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

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vector<tlll> arr(n);
    for (auto &[h, w, s] : arr)
        cin>>h>>w>>s;
    ll total = 1LL<<n;
    sort(arr.begin(), arr.end(), [](const tlll &a, const tlll &b) {
        return a[1]+a[2] > b[1]+b[2];
    });
    vp dp(total, {0, 0});
    for (i=0;i<n;i++) {
        auto [h, w, s] = arr[i];
        dp[1LL<<(n-i-1)] = {h, s};
    }
    for (ll mask=1;mask<total;mask++) {
        ll ctz = __builtin_ctzll(mask);
        auto [hh, ss] = dp[mask];
        for (i=ctz-1;i>=0;i--) {
            auto [h, w, s] = arr[n-i-1];
            if (w <= ss)
                dp[mask | (1LL<<i)] = {
                    hh+h, min(ss-w, s)
                };
        }
    }
    ll ans = -1;
    for (i=0;i<total;i++)
        if (dp[i].first >= m)
            ans = max(ans, dp[i].second);
    if (ans == -1) {
        cout<<"Mark is too tall\n";
    }
    else cout<<ans<<endl;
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
