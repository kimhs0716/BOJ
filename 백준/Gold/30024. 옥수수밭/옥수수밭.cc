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
    ll r, c; cin>>r>>c;
    vvl arr(r, vl(c)); cin>>arr;
    vvl vis(r, vl(c));
    priority_queue<tlll> pq;
    for (i=0;i<c;i++) {
        if (vis[0][i]==0) {
            pq.push({arr[0][i], 0, i});
            vis[0][i] = 1;
        }
        if (vis[r-1][i]) continue;
        pq.push({arr[r-1][i], r-1, i});
        vis[r-1][i] = 1;
    }
    for (i=0;i<r;i++) {
        if (vis[i][0]==0) {
            pq.push({arr[i][0], i, 0});
            vis[i][0] = 1;
        }
        if (vis[i][c-1]) continue;
        pq.push({arr[i][c-1], i, c-1});
        vis[i][c-1] = 1;
    }
    ll dr[] = {0, 1, 0, -1};
    ll dc[] = {1, 0, -1, 0};
    ll k; cin>>k;
    while (k--) {
        auto [x, rr, cc] = pq.top();
        pq.pop();
        cout<<rr+1<<' '<<cc+1<<endl;
        for (i=0;i<4;i++) {
            ll nr = rr+dr[i];
            ll nc = cc+dc[i];
            if (nr<0 || nr>=r) continue;
            if (nc<0 || nc>=c) continue;
            if (vis[nr][nc]) continue;
            vis[nr][nc] = 1;
            pq.push({arr[nr][nc], nr, nc});
        }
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
