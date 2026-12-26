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
    vector<ll> L(N),R(N),S(Q),E(Q),LL(N),RR(N);
    rep(i,N) cin >> L[i] >> R[i];
    rep(i,Q) cin >> S[i] >> E[i];

    LL = L;
    RR = R;
    sort(ALL(LL));
    sort(ALL(RR));

    rep(i,Q){
        auto itrR = lower_bound(ALL(LL),E[i]);
        auto itrL = upper_bound(ALL(RR),S[i]);
        int res = N - distance(LL.begin(),itrR);
        res += distance(RR.begin(),itrL);
        cout << res << endl;
        //cout << N - distance(LL.begin(),itrR) << " " << distance(RR.begin(),itrL) << endl;
    }
}