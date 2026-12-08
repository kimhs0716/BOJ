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
constexpr ll INF = 2e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

void solve(ll tc) {
    ll i, j;
    ll n; cin>>n;
    vector<string> arr(n);
    vl mod(n), len(n);
    cin>>arr;
    ll k; cin>>k;
    for (i=0;i<n;i++) {
        auto &s = arr[i];
        len[i] = s.size();
        for (auto ch : s) {
            mod[i] *= 10;
            mod[i] += ch - '0';
            mod[i] %= k;
        }
    }
    // cout<<mod<<endl;
    // cout<<len<<endl;
    vl m(51);
    m[0] = 1;
    for (i=1;i<m.size();i++) {
        m[i] = m[i-1]*10%k;
    }
    ll total = 1LL << n;
    vvl dp(total, vl(k));
    dp[0][0] = 1;
    for (ll mask=0;mask<total;mask++) {
        for (i=0;i<n;i++) {
            if ((mask>>i)&1) continue;
            for (j=0;j<k;j++) {
                ll nj = (j*m[len[i]]%k+mod[i])%k;
                dp[mask | (1LL<<i)][nj] += dp[mask][j];
            }
        }
    }
    ll ja = dp[total-1][0];
    ll mo = 1;
    for (i=1;i<=n;i++)
        mo *= i;
    ll g = gcd(ja, mo);
    cout<<ja/g<<'/'<<mo/g<<endl;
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
