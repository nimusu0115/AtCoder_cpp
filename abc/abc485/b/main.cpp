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
    int N,M;
    cin >> N >> M;
    vector<string> S(N);
    rep(i,N) cin >> S[i];
    bool flg1 = true,flg2 = true;
    rep(i,M){
        if(S[0][i] == 'x') flg1 = false;
        if(S[0][i] == 'o') flg2 = false;
    }

    if(flg1){
        rep(i,N) if(S[i][0] == 'x'){
            cout << "Faucet" << " " << i + 1 << endl;
            return 0;
        }
    }
    if(flg2){
        cout << "Faucet" << " " << 1 << endl;
        return 0;
    }

    rep(i,M){
        if(S[0][i] == 'x') cout << "Drain" << " " << i + 1 << endl;
    }
}