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
    vvl arr(n, vl(n));
    cin>>arr;
    vp pos(n*n+1);
    map<pll, ll> id;
    ll cur = n*n-1;
    ll dr[] = {0, 1, 0, -1};
    ll dc[] = {1, 0, -1, 0};
    ll dir = 0;
    ll len = n;
    ll r=0, c=-1;
    for (i=0;i<n/2;i++) {
        for (j=0;j<len;j++) {
            r += dr[dir];
            c += dc[dir];
            id[{r, c}] = cur;
            pos[cur--] = {r, c};
        }
        dir++;
        len--;
        for (j=0;j<len;j++) {
            r += dr[dir];
            c += dc[dir];
            id[{r, c}] = cur;
            pos[cur--] = {r, c};
        }
        dir++;
        for (j=0;j<len;j++) {
            r += dr[dir];
            c += dc[dir];
            id[{r, c}] = cur;
            pos[cur--] = {r, c};
        }
        dir++;
        len--;
        for (j=0;j<len;j++) {
            r += dr[dir];
            c += dc[dir];
            id[{r, c}] = cur;
            pos[cur--] = {r, c};
        }
        dir=0;
    }
    vl st;
    for (i=1;i<n*n;i++) {
        auto [r, c] = pos[i];
        if (arr[r][c] == 0) break;
        st.push_back(arr[r][c]);
    }
    ll dm[] = {0, 3, 1, 2, 0};
    // cout<<st<<endl;
    tlll ans {};
    vl del, nst;
    while (m--) {
        ll d, s; cin>>d>>s;
        d = dm[d];
        r = c = n>>1;
        for (i=0;i<s;i++) {
            r += dr[d];
            c += dc[d];
            ll idx = id[{r, c}];
            if (idx-1 < st.size()) del.push_back(idx-1);
        }
        while (del.size()) {
            st.erase(st.begin() + del.back());
            del.pop_back();
        }
        // cout<<st<<endl;
        while (true) {
            bool flag = false;
            ll prev = 0;
            vl rem(st.size());
            for (i=0;i<st.size();i++) {
                if (st[prev] == st[i]) continue;
                if (i-prev >= 4) {
                    flag = true;
                    ans[st[prev]-1] += i-prev;
                    for (j=prev;j<i;j++)
                        rem[j] = 1;
                }
                prev = i;
            }
            if (st.size()-prev >= 4) {
                flag = true;
                for (i=prev;i<st.size();i++)
                    rem[i] = 1;
                ans[st[prev]-1] += i-prev;
            }
            if (!flag) break;
            for (i=0;i<st.size();i++)
                if (rem[i]==0) nst.push_back(st[i]);
            swap(nst, st);
            // cout<<st<<endl;
            nst.clear();
        }
        if (st.empty()) continue;
        ll prev = 0;
        for (i=0;i<st.size();i++) {
            if (st[prev] == st[i]) continue;
            nst.push_back(i-prev);
            nst.push_back(st[prev]);
            prev = i;
        }
        nst.push_back(st.size()-prev);
        nst.push_back(st[prev]);
        swap(nst, st);
        nst.clear();
        while (st.size() >= n*n) st.pop_back();
        // cout<<st<<endl;
        // for (i=0;i<n;i++) {
        //     for (j=0;j<n;j++) {
        //         if (id[{i, j}]-1 < st.size())
        //             cout<<st[id[{i, j}]-1]<<' ';
        //         else cout<<"0 ";
        //     }
        //     cout<<endl;
        // }
    }
    // cout<<ans[0]<<' ';
    // cout<<ans[1]<<' ';
    // cout<<ans[2]<<endl;
    cout<<ans[0]+2*ans[1]+3*ans[2]<<endl;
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
