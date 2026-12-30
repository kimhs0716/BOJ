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
    string s, t;
    while (cin>>s>>t) {
        ll n = s.size(), m = t.size();
        vvl dp(n+1,vl(m+1));
        vvp prev(n+1, vp(m+1, {-1, -1}));
        for (i=0;i<n;i++) {
            for (j=0;j<m;j++) {
                if (s[i]==t[j]) {
                    dp[i+1][j+1] = dp[i][j]+1;
                    prev[i+1][j+1] = {i, j};
                }
                else {
                    ll pi = i, pj = j+1;
                    if (dp[i][j+1] < dp[i+1][j]) {
                        ++pi; --pj;
                    }
                    dp[i+1][j+1] = dp[pi][pj];
                    prev[i+1][j+1] = {pi, pj};
                }
            }
        }
        // for (auto &v : dp) cout<<v<<endl;
        vp path;
        i=n, j=m;
        while (dp[i][j]) {
            if (s[i-1]==t[j-1])
                path.push_back({i, j});
            tie(i, j) = prev[i][j];
        }
        // for (auto [i, j] : path | views::reverse) {
        //     cout<<i<<' '<<j<<endl;
        // }
        ll si=0, ti=0;
        string ans;
        for (auto [pi, pj] : path | views::reverse) {
            while (si<pi-1)
                ans.push_back(s[si++]);
            while (ti<pj-1)
                ans.push_back(t[ti++]);
            ans.push_back(s[si++]);
            ti++;
        }
        while (si<s.size())
            ans.push_back(s[si++]);
        while (ti<t.size()) {
            ans.push_back(t[ti++]);
        }
        cout<<ans<<endl;
    }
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
