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
    vp dp(n/2+1, {INF, INF}), ndp(n/2+1);
    dp[0].second = dp[1].first = 0;
    for (i=0;i<n-1;i++) {
        fill(ndp.begin(), ndp.end(), pll{INF, INF});
        ll x; cin>>x;
        for (j=0;j<=n/2;j++) {
            if (j)
                ndp[j].first = min(dp[j-1].first, dp[j-1].second+x);
            ndp[j].second = min(dp[j].second, dp[j].first+x);
        }
        swap(dp, ndp);
        // cout<<"=====\n";
        // for (auto [a, b] : dp) {
        //     if (a==INF) cout<<"X ";
        //     else cout<<a<<' ';
        //     if (b==INF) cout<<"X ";
        //     else cout<<b<<' ';
        //     cout<<endl;
        // }
    }
    cout<<min(dp.back().first, dp.back().second)<<endl;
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
