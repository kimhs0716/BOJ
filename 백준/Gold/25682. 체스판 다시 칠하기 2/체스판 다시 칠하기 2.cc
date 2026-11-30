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
    ll r, c, k; cin>>r>>c>>k;
    vvl pre(r+1, vl(c+1));
    for (i=1;i<=r;i++) {
        string s; cin>>s;
        for (j=1;j<=c;j++) {
            pre[i][j] = pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1] + ((s[j-1]=='B')^((i+j)&1));
        }
    }
    // for (i=0;i<=r;i++) {
    //     for (j=0;j<=c;j++)
    //         cout<<pre[i][j]<<' ';
    //     cout<<endl;
    // }
    ll ans = INF;
    for (i=0;i+k<=r;i++) {
        for (j=0;j+k<=c;j++) {
            ll cur = pre[i+k][j+k];
            cur -= pre[i][j+k];
            cur -= pre[i+k][j];
            cur += pre[i][j];
            ans = min({ans, cur, k*k-cur});
        }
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
