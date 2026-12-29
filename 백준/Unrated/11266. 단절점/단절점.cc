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
    vvl adj(n);
    vp edges(m);
    for (auto &[u, v] : edges) {
        cin>>u>>v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vl num(n), low(n), vis(n);
    ll time = 0;
    vvl bcc, bn(n);
    vp st;
    function<void(ll, ll)> dfs = [&](ll u, ll p) {
        num[u] = low[u] = time++;
        vis[u] = 1;
        for (ll v : adj[u]) {
            if (vis[v] == 0) { // tree edge
                st.push_back({u, v});
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] >= num[u]) {
                    // v의 서브트리에서 u보다 위로 올라갈 수 있는 back edge가 존재하지 않음
                    // BCC 추출
                    set<ll> s;
                    while (true) {
                        auto [uu, vv] = st.back();
                        st.pop_back();
                        s.insert(uu);
                        s.insert(vv);
                        if (uu==u && vv==v)
                            break;
                    }
                    ll id = bcc.size();
                    bcc.push_back({});
                    for (auto x : s) {
                        bn[x].push_back(id);
                        bcc.back().push_back(x);
                    }
                }
            }
            else if (vis[v] == 1) { // back edge
                st.push_back({u, v});
                low[u] = min(low[u], num[v]);
            }
        }
        vis[u] = 2;
    };
    for (i=0;i<n;i++)
        if (vis[i]==0)
            dfs(i, -1);
    // for (i=0;i<n;i++) {
    //     cout<<"bn["<<i<<"]: "<<bn[i]<<endl;
    // }
    // for (auto &v : bcc) {
    //     cout<<v<<endl;
    // }
    vl ans;
    for (i=0;i<n;i++) {
        if (bn[i].size()>1)
            ans.push_back(i+1);
    }
    cout<<ans.size()<<endl;
    for (auto x : ans) cout<<x<<' '; cout<<endl;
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
