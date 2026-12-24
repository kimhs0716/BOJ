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
    string s; cin>>s;
    ll k; cin>>k;
    vector dp(s.size(), vector(10, vvl(10, vl(2, -1))));
    function<ll(ll, ll, bool, bool)> dfs = [&](ll pos, ll cnt, bool ti, bool st) {
        if (pos==s.size()) return cnt;
        ll &ret = dp[pos][cnt][ti][st];
        if (ret != -1) return ret;
        ll lim = ti ? s[pos]-'0' : 9;
        ret = 0;
        for (ll d=0;d<=lim;d++) {
            bool nt = ti && (d==lim);
            bool ns = st || (d!=0);
            ll nc = cnt + (ns && d==k);
            ret += dfs(pos+1, nc, nt, ns);
        }
        return ret;
    };
    cout<<dfs(0, 0, 1, 0)<<endl;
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
