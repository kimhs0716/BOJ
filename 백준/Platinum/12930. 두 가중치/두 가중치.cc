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
    vvp adj(n, vp(n));
    for (i=0;i<n;i++) {
        string s; cin>>s;
        for (j=0;j<n;j++)
            if (s[j]!='.')
                adj[i][j].first = s[j]-'0';
    }
    for (i=0;i<n;i++) {
        string s; cin>>s;
        for (j=0;j<n;j++)
            if (s[j]!='.')
                adj[i][j].second = s[j]-'0';
    }
    vvl dist(9*n+1, vl(n, INF));
    priority_queue<tlll, vector<tlll>, greater<>> pq;
    for (i=0;i<=9*n;i++)
        dist[i][0] = 0;
    pq.push({0, 0, 0});
    while (pq.size()) {
        auto [d1, d2, u] = pq.top();
        pq.pop();
        if (dist[d1][u] != d2) continue;
        for (ll v=0;v<n;v++) {
            auto [w1, w2] = adj[u][v];
            if (w1==0) continue;
            ll nd1 = d1+w1, nd2 = d2+w2;
            if (dist[nd1][v] > nd2) {
                for (ll d=nd1;d<=9*n;d++)
                    dist[d][v] = min(dist[d][v], nd2);
                pq.push({nd1, nd2, v});
            }
        }
    }
    ll ans = INF;
    for (i=1;i<=9*n;i++) {
        if (dist[i][1] == INF) continue;
        ans = min(ans, i*dist[i][1]);
        // cout<<i<<": "<<dist[i]<<endl;
    }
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
