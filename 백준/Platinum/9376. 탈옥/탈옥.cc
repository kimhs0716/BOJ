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
constexpr ll INF = 2e18;
constexpr ld eps = 1e-8;

void preprocess() {
    ll i, j;
}

void solve(ll tc) {
    ll i, j;
    ll r, c; cin>>r>>c;
    vvl arr(r+2, vl(c+2));
    pll s1={-1, -1}, s2={-1, -1};
    for (i=0;i<r;i++) {
        string s; cin>>s;
        for (j=0;j<c;j++) {
            if (s[j] == '#') arr[i+1][j+1] = 1;
            if (s[j] == '*') arr[i+1][j+1] = 2;
            if (s[j] == '$') {
                if (s1.first == -1) s1 = {i+1, j+1};
                else s2 = {i+1, j+1};
            }
        }
    }
    // cout<<s1.first<<' '<<s1.second<<endl;
    // cout<<s2.first<<' '<<s2.second<<endl;
    ll dr[] = {0, 1, 0, -1};
    ll dc[] = {1, 0, -1, 0};
    auto dist = [&](pll s={0, 0}) {
        vvl d(r+2, vl(c+2, INF));
        deque<pll> dq;
        auto [rr, cc] = s;
        d[rr][cc] = 0;
        dq.push_back({rr, cc});
        while (dq.size()) {
            auto [rr, cc] = dq.front();
            dq.pop_front();
            for (i=0;i<4;i++) {
                ll nr = rr+dr[i];
                ll nc = cc+dc[i];
                if (nr<0 || nr>=r+2) continue;
                if (nc<0 || nc>=c+2) continue;
                if (arr[nr][nc] == 2) continue;
                if (arr[nr][nc] == 1) {
                    if (d[nr][nc] > d[rr][cc]+1) {
                        d[nr][nc] = d[rr][cc]+1;
                        dq.push_back({nr, nc});
                    }
                }
                if (arr[nr][nc] == 0) {
                    if (d[nr][nc] > d[rr][cc]) {
                        d[nr][nc] = d[rr][cc];
                        dq.push_front({nr, nc});
                    }
                }
            }
        }
        return d;
    };
    vvl dist1 = dist(s1);
    vvl dist2 = dist(s2);
    vvl dist3 = dist();
    ll ans = INF;
    for (i=0;i<r+2;i++) {
        for (j=0;j<c+2;j++) {
            ans = min(ans, dist1[i][j]+dist2[i][j]+dist3[i][j]-2*(arr[i][j]==1));
        }
    }
    cout<<ans<<endl;
}

int main() {
    setup();
    preprocess();

    ll testcase = 1;
    cin >> testcase;
    for (ll i = 1; i <= testcase; i++) {
        solve(i);
    }
}
