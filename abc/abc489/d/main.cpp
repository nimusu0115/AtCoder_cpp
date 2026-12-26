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
    vector<int> A(N);
    rep(i,N) cin >> A[i];
    rep(i,N) A[i]--;

    vector<int> in(N,0);
    vector<bool> botti(N,false);
    rep(i,N) in[A[i]]++;
    
    rep(i,N){
        if(botti[i]) continue;
        if(in[i] == 0){
            int j = i;
            while(true){
                if(in[j] != 0) break;
                botti[j] = true;
                in[A[j]]--;
                j = A[j];
            }
        }
    }

    int ans = 0;
    rep(i,N) if(botti[i] == false) ans++;
    cout << ans << endl;
    //rep(i,N) cout << in[i] << endl;
} 