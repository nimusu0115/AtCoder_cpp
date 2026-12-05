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
    ll N,K;
    cin >> N >> K;
    string S;
    cin >> S;

    vector<bool> on(N,false);

    int ans = 0;
    rep(i,N){
        if(S[i] == '.') continue;
        if(on[i]) continue;

        ans++;
        int r = i;
        while(r < N){
            if(S[r] == '.') break;
            if(S[r] == 'o') on[r] = true;
            r += K;
        }
    }

    cout << ans << endl;
}