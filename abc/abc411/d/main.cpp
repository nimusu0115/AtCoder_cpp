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

int main() {
    int N,Q;
    cin >> N >> Q;
    vector<int> c(Q),p(Q);
    vector<string> s(Q,"");
    rep(i,Q){
        cin >> c[i] >> p[i];
        if(c[i] == 2) cin >> s[i];
    }
    rep(i,Q) reverse(ALL(s[i]));

    int t = 0;
    string ans = "";
    rrep(i,Q){
        if(t == 0){
            if(c[i] != 3) continue;
            t = p[i];
        }
        if(t != 0){
            if(c[i] == 1) if(p[i] == t) t = 0;
            if(c[i] == 2) if(p[i] == t) ans += s[i];
            if(c[i] == 3) continue;
        }
    }

    reverse(ALL(ans));
    cout << ans << endl;
}