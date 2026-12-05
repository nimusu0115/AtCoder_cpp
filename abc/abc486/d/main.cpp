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
    ll N;
    cin >> N;
    vector<ll> L(N),P(N);
    rep(i,N) cin >> L[i] >> P[i];

    vector<vector<ll>> dp(N + 10,vector<ll>(N + 10,llinf));

    dp[0][1] = 0;
    rep(i,N){
        rep(j,N + 5){
            //戦わない
            chmin(dp[i + 1][j],dp[i][j]);

            //戦う
            if(j >= L[i]) chmin(dp[i + 1][j + 1],dp[i][j] + P[i]);
        }
    }

    ll ans = llinf;
    rep(j,N + 5) if(j >= L[N - 1]) chmin(ans,dp[N - 1][j] + P[N - 1]);

    /*rep(i,N){
        rep(j,N){
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }*/

    if(ans == llinf) cout << -1 << endl;
    else cout << ans << endl;
}