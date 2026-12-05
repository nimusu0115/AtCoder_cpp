//Library source:
//https://github.com/nimusu0115/AtCoder_cpp

#include<bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using mint = modint998244353;
#define ll long long
#define rep(i,n) for(ll i = 0;i < n;i++)
#define rrep(i,n) for(ll i = n - 1;i >= 0;i--)
#define onerep(i,n) for(ll i = 1;i <= n;i++)
#define ALL(a)  (a).begin(),(a).end()
const int inf = 1<<30;
const ll llinf = 1LL<<60;
const double PI = 3.141592653589;
template<class T> void chmax(T& a,T b){ if(a < b) a = b;}
template<class T> void chmin(T& a,T b){ if(a > b) a = b;}

int string_to_int(string s) {
    int res = 0;

    for (char c : s) {
        int x;
        if (c == '*') {
            x = 0;
        } else {
            x = c - 'a' + 1;
        }
        res = res * 27 + x;
    }

    return res;
}

int main() {
    int N,M;
    cin >> N >> M;
    vector<string> S(N);
    rep(i,N) cin >> S[i];

    unordered_map<int,int> m0;
    unordered_map<int,int> m1;
    unordered_map<int,int> m2;

    rep(i,N){
        m0[string_to_int(S[i])]++;

        rep(j,M){
            string s = "";
            rep(k,M){
                if(k != j) s += S[i][k];
                else s += "*";
            }
            m1[string_to_int(s)]++;
        }

        rep(j,M - 1){
            for(int k = j + 1;k < M;k++){
                string s = "";
                rep(l,M){
                    if(l != j && l != k) s += S[i][l];
                    else s += "*";
                }
                m2[string_to_int(s)]++;
            }
        }
    }

    ll ans = 0;
    for(auto [key,value] : m2) ans += 1LL * value * (value - 1) / 2;
    for(auto [key,value] : m1) ans -= 1LL * (M - 2) * value * (value - 1) / 2;
    for(auto [key,value] : m0) ans += 1LL * (M - 1) * (M - 2) * value * (value - 1) / 2 / 2;

    cout << ans << endl;
}