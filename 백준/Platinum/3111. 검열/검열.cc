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
    string s, t; cin>>s>>t;
    vl st1, st2;
    ll turn = 0;
    while (true) {
        bool fflag = false;
        ll l=0, r=t.size()-1;
        while (true) {
            bool flag = false;
            turn++;
            if (turn&1) {
                while (l<=r) {
                    st1.push_back(t[l++]);
                    if (st1.size() >= s.size()) {
                        bool check = 1;
                        for (i=0;i<s.size();i++) {
                            if (s[s.size()-i-1] != st1[st1.size()-i-1])
                                check = 0;
                        }
                        if (check) {
                            for (i=0;i<s.size();i++)
                                st1.pop_back();
                            flag = true;
                            fflag = true;
                            break;
                        }
                    }
                }
            }
            else {
                while (l<=r) {
                    st2.push_back(t[r--]);
                    if (st2.size() >= s.size()) {
                        bool check = 1;
                        for (i=0;i<s.size();i++) {
                            if (s[i] != st2[st2.size()-i-1])
                                check = 0;
                        }
                        if (check) {
                            for (i=0;i<s.size();i++)
                                st2.pop_back();
                            flag = true;
                            fflag = true;
                            break;
                        }
                    }
                }
            }
            if (!flag) break;
        }
        if (!fflag) break;
        t.clear();
        for (i=0;i<st1.size();i++)
            t.push_back(st1[i]);
        st1.clear();
        while (st2.size()) {
            t.push_back(st2.back());
            st2.pop_back();
        }
        // cout<<t<<endl;
        turn++;
    }
    // for (auto ch : st1) cout<<(char)ch; cout<<endl;
    // for (auto ch : st2) cout<<(char)ch; cout<<endl;
    while (st1.size()) {
        st2.push_back(st1.back());
        st1.pop_back();
    }
    // for (auto ch : st2) cout<<(char)ch; cout<<endl;
    while (st2.size()) {
        st1.push_back(st2.back());
        st2.pop_back();
        if (st1.size()>=s.size()) {
            bool check = 1;
            for (i=0;i<s.size();i++) {
                if (s[s.size()-i-1] != st1[st1.size()-i-1])
                    check = 0;
            }
            if (check) {
                for (i=0;i<s.size();i++)
                    st1.pop_back();
            }
        }
    }
    for (auto ch : st1) cout<<(char)ch; cout<<endl;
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
