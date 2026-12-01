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
    ll n; cin>>n;
    vl arr(n); cin>>arr;
    vvl dp(n, vl(n));
    for (i=0;i<n;i++) {
        dp[i][i] = arr[i];
        if (i==0) dp[n-1][0] = max(arr[n-1], arr[0]);
        else dp[i-1][i] = max(arr[i-1], arr[i]);
    }
    for (ll len=3;len<=n;len++) {
        for (ll l=0;l<n;l++) {
            ll r = (l+len-1)%n;
            ll &t = dp[l][r];
            if (arr[(l+1)%n] < arr[r])
                t = max(t, arr[l]+dp[(l+1)%n][(r-1+n)%n]);
            else t = max(t, arr[l]+dp[(l+2)%n][r]);
            if (arr[l] < arr[(r-1+n)%n])
                t = max(t, arr[r]+dp[l][(r-2+n)%n]);
            else t = max(t, arr[r]+dp[(l+1)%n][(r-1+n)%n]);
        }
    }
    // for (i=0;i<n;i++) {
    //     for (j=0;j<n;j++)
    //         cout<<dp[i][j]<<' ';
    //     cout<<endl;
    // }
    ll ans = 0;
    for (i=0;i<n;i++) {
        ans = max(ans, dp[(i+1)%n][i]);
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

