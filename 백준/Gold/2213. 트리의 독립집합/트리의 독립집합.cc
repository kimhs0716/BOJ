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
    ll n; cin>>n;
    vl arr(n);
    for (auto &x : arr) cin>>x;
    vvl adj(n);
    for (i=0;i<n-1;i++) {
        ll u, v; cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vp dp(n);
    vector<unordered_set<ll>> bt(n);
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        dp[u].first = arr[u];
        for (ll v : adj[u]) {
            if (v==p) continue;
            dfs(v, u);
            dp[u].first += dp[v].second;
            if (dp[v].first > dp[v].second)
                bt[u].insert(v);
            dp[u].second += max(dp[v].first, dp[v].second);
        }
    };
    dfs(0, -1);
    cout<<max(dp[0].first, dp[0].second)<<endl;
    vl ans;
    vector<tlll> st;
    st.push_back({0, -1, dp[0].first > dp[0].second});
    while (st.size()) {
        auto [u, p, t] = st.back();
        st.pop_back();
        if (t) {
            ans.push_back(u);
            for (ll v : adj[u]) {
                if (v==p) continue;
                st.push_back({v, u, 0});
            }
        }
        else {
            for (ll v : adj[u]) {
                if (v==p) continue;
                st.push_back({v, u, (ll)bt[u].count(v)});
            }
        }
    }
    sort(ans.begin(), ans.end());
    for (auto x : ans) cout<<x+1<<' '; cout<<endl;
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
