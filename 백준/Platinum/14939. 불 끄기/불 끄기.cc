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
    vvl arr(10, vl(10));
    for (i=0;i<10;i++) {
        string s; cin>>s;
        for (j=0;j<10;j++)
            arr[i][j] = s[j]=='O';
    }
    auto check = [&](ll mask) {
        vvl tmp(arr);
        ll ret = 0;
        for (ll i=0;i<10;i++) {
            if ((mask>>i)&1) {
                if (i>0) tmp[0][i-1] ^= 1;
                tmp[0][i] ^= 1;
                tmp[1][i] ^= 1;
                if (i<9) tmp[0][i+1] ^= 1;
            }
        }
        for (i=1;i<10;i++) {
            for (j=0;j<10;j++) {
                if (tmp[i-1][j]) {
                    ret++;
                    if (j>0) tmp[i][j-1] ^= 1;
                    tmp[i-1][j] ^= 1;
                    tmp[i][j] ^= 1;
                    if (i<9) tmp[i+1][j] ^= 1;
                    if (j<9) tmp[i][j+1] ^= 1;
                }
            }
        }
        for (ll i=0;i<10;i++)
            if (tmp[9][i]) return INF;
        // cout<<mask<<": "<<ret<<endl;
        // for (auto &v : tmp)
        //     cout<<v<<endl;
        return ret+__builtin_popcountll(mask);
    };
    ll ans = INF;
    for (ll mask=0;mask<1024;mask++)
        ans = min(ans, check(mask));
    if (ans == INF) ans = -1;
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
