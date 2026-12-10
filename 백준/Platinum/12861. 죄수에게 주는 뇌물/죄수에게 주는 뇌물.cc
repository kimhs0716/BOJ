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
    ll n, k; cin>>n>>k;
    vl arr(k);
    for (auto &x : arr) cin>>x;
    sort(arr.begin(), arr.end());
    vl diff(k+1);
    diff[0] = arr[0]-1;
    for (i=1;i<k;i++) {
        diff[i] = arr[i]-arr[i-1]-1;
    }
    diff[k] = n-arr[k-1];
    // cout<<diff<<endl;
    k++;
    vvl dp(k, vl(k, INF));
    for (i=0;i<k;i++) dp[i][i] = 0;
    for (ll len=2;len<=k;len++) {
        for (ll l=0;l+len-1<k;l++) {
            ll r = l+len-1;
            for (i=l+1;i<=r;i++) {
                ll cur = dp[l][i-1] + dp[i][r];
                cur += arr[i-1] - (l==0?0:arr[l-1]) - 1;
                cur += (r==k-1?n+1:arr[r]) - arr[i-1] - 1;
                dp[l][r] = min(dp[l][r], cur);
            }
        }
    }
    cout<<dp[0][k-1]<<endl;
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
