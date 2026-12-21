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

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    if (m==n) {
        cout<<accumulate(arr.begin(), arr.end(), 0LL)<<endl;
        return;
    }
    deque<pll> dq;
    vl dp(n, INF);
    for (i=0;i<=m;i++) {
        dp[i] = arr[i];
        while (dq.size() && dq.back().first>dp[i])
            dq.pop_back();
        dq.push_back({dp[i], i});
        while (dq.size() && (dq.front().first>dp[i] || dq.front().second<=i-m-1))
            dq.pop_front();
    }
    for (i=m+1;i<n;i++) {
        dp[i] = dq.front().first+arr[i];
        while (dq.size() && dq.back().first>dp[i])
            dq.pop_back();
        dq.push_back({dp[i], i});
        while (dq.size() && (dq.front().first>dp[i] || dq.front().second<=i-m-1))
            dq.pop_front();
    }
    // cout<<dp<<endl;
    ll ans = accumulate(arr.begin(), arr.end(), 0LL);
    ans -= *min_element(dp.end()-m-1, dp.end());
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
