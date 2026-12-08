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
    vl arr(n);
    for (i=0;i<n;i++) {
        char ch; cin>>ch;
        arr[i] = ch=='<';
    }
    vl ans1, ans2, st;
    function<void()> f = [&]() {
        ll idx = st.size();
        if (idx==n+1) {
            ans2 = st;
            if (ans1.empty()) ans1 = st;
            return;
        }
        for (ll nxt=0;nxt<=9;nxt++) {
            bool used = false;
            for (ll i=0;i<idx;i++)
                if (st[i] == nxt)
                    used = true;
            if (used) continue;
            if (idx>0 && (arr[idx-1] ^ (st[idx-1]<nxt)))
                continue;
            st.push_back(nxt);
            f();
            st.pop_back();
        }
    };
    f();
    for (auto x : ans2) cout<<x; cout<<endl;
    for (auto x : ans1) cout<<x; cout<<endl;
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
