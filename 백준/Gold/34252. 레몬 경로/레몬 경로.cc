#include <bits/stdc++.h>
#pragma GCC optimize ("O3,unroll-loops")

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

// constexpr ll MOD = 1e9+7;
constexpr ll MOD = 998'244'353;
constexpr ll INF = 4e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

ll modpow(ll n, ll k) {
    ll ret = 1;
    while (k) {
        if (k&1) ret = ret*n%MOD;
        n = n*n%MOD;
        k >>= 1;
    }
    return ret;
}

void solve(ll tc) {
    ll i, j;
    ll n, m; cin>>n>>m;
    vvp adj(n);
    while (m--) {
        ll u, v, w; cin>>u>>v>>w;
        if (u==v) continue;
        --u; --v;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vl vis(n), cnt(n), ans(n), tmp;
    queue<ll> q;
    q.push({0});
    cnt[0] = 1;
    while (q.size()) {
        tmp.clear();
        ll sz = q.size();
        while (sz--) {
            ll cur = q.front();
            q.pop();
            tmp.push_back(cur);
            vis[cur] = 2;
        }
        for (auto cur : tmp) {
            for (auto [nxt, w] : adj[cur]) {
                if (vis[nxt]==2) continue;
                if (vis[nxt]==0) {
                    q.push(nxt);
                    vis[nxt] = 1;
                }
                cnt[nxt] = (cnt[nxt] + cnt[cur]) % MOD;
                ans[nxt] = (ans[nxt] + ans[cur] + w*cnt[cur]) % MOD;
            }
        }
    }
    for (i=1;i<n;i++)
        cout<<ans[i]*modpow(cnt[i], MOD-2)%MOD<<endl;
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
