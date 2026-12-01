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
    ll n, m; cin>>n>>m;
    if (n==m) {
        cout<<0<<endl;
        return;
    }
    constexpr ll MAX = 500000;
    vector<array<ll, 2>> vis(MAX+1);
    ll time = 0;
    queue<ll> q;
    q.push(n);
    vis[n][0] = 0;
    while (q.size()) {
        ll sz = q.size();
        time++;
        while (sz--) {
            ll x = q.front();
            q.pop();
            if (x-1>=0 && vis[x-1][time&1]==0) {
                vis[x-1][time&1] = time;
                q.push(x-1);
            }
            if (x+1<=MAX && vis[x+1][time&1]==0) {
                vis[x+1][time&1] = time;
                q.push(x+1);
            }
            if (x*2<=MAX && vis[x<<1][time&1]==0) {
                vis[x<<1][time&1] = time;
                q.push(x<<1);
            }
        }
    }
    for (i=1;m+i*(i+1)/2<=MAX;i++) {
        if (vis[m+i*(i+1)/2][i&1] <= i) {
            cout<<i<<endl;
            return;
        }
    }
    cout<<"-1\n";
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
