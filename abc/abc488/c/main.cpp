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
    string S;
    cin >> S;

    int one = 0;
    rep(i,N) if(S[i] == '1') one++;

    int matomari = 0;
    rep(i,one) if(S[i] == '1') matomari++;

    int cnt = matomari;
    //cout << cnt << endl;
    for(int i = 0;i < N - one;i++){
        if(S[i] == '1') cnt--;
        if(S[i + one] == '1') cnt++;

        matomari = max(matomari,cnt);
        //cout << cnt << endl;
    }

    cout << one - matomari << endl;
}