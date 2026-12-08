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
    vl arr(n); cin>>arr;
    ll q; cin>>q;
    vector<array<ll, 4>> query(q); // [B, L, R, idx]
    ll bs = max<ll>(1, sqrt(n));
    vl ans(q);
    for (i=0;i<q;i++) {
        auto &[B, R, L, idx] = query[i];
        cin>>L>>R;
        --L; --R;
        B = L / bs;
        idx = i;
    }
    sort(query.begin(), query.end());
    ll l=0, r=-1;
    vl freq(100001), cnt(n+1);
    ll mx = 0;
    auto add = [&](ll x) {
        if (freq[x]) cnt[freq[x]]--;
        cnt[++freq[x]]++;
        mx = max(mx, freq[x]);
    };
    auto erase = [&](ll x) {
        cnt[freq[x]]--;
        if (freq[x]==mx && cnt[freq[x]]==0)
            mx--;
        freq[x]--;
        if (freq[x]) cnt[freq[x]]++;
    };
    for (auto [B, R, L, idx] : query) {
        while (r<R) add(arr[++r]);
        while (L<l) add(arr[--l]);
        while (R<r) erase(arr[r--]);
        while (l<L) erase(arr[l++]);
        ans[idx] = mx;
    }
    for (auto x : ans)
        cout<<x<<' ';
    cout<<endl;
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
