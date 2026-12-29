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
    ll n, k; cin>>n>>k;
    string tmp, s; cin>>tmp;
    bool first = 1;
    for (i=0;i<n;i++) {
        if (tmp[i] == '0' && first) {
            k--;
        }
        else {
            first = 0;
            s.push_back(tmp[i]);
        }
    }
    n = s.size();
    if (k<=0) {
        if (n==0 && k==0) cout<<"1\n";
        else cout<<"0\n";
        return;
    }
    // cout<<n<<' '<<k<<' '<<s<<endl;
    vvl dp(n+1, vl(k+1));
    dp[0][0] = 1;
    ll prev = 0;
    for (i=1;i<=n;i++) {
        for (j=1;j<=k;j++) {
            dp[i][j] = dp[i-1][j-1];
            if (prev) {
                dp[i][j] += dp[prev][j];
                dp[i][j] %= MOD;
            }
        }
        if (s[i-1]!='0') prev = i;
    }
    // for (auto &v : dp) cout<<v<<endl;
    cout<<dp.back().back()<<endl;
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
