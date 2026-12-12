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
    int N;
    cin >> N;
    vector<ll> P(N);
    rep(i,N) cin >> P[i];
    rep(i,N) P[i]--;

    vector<vector<ll>> dob(30,vector<ll>(N));
    dob[0] = P;
    rep(i,29){
        rep(j,N) dob[i + 1][j] = dob[i][dob[i][j]];
    }

    vector<ll> saigo(N);
    rep(i,N) saigo[dob[29][i]]++;
    
    ll ans = 0;
    rep(i,N) ans += saigo[i] * (saigo[i] - 1) / 2;
    cout << ans << endl;
}