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
    vector<int> A(N),X(M),Y(M);
    rep(i,N) cin >> A[i];
    rep(i,M) cin >> X[i] >> Y[i];

    vector<bool> in(10000,false);
    rep(i,N) in[A[i] - 1] = true;
    rep(i,M){
        in[X[i] - 1] = false;
        in[Y[i] - 1] = true;
    }

    int cnt = 0;
    rep(i,1000){
        if(in[i]){
            cout << i + 1;
            cnt++;
            if(cnt < N) cout << " ";
        }
    }

    cout << endl;
}