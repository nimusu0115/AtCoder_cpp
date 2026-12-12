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

    vector<pair<int,int>> S(N),T(M);
    rep(i,N) cin >> S[i].first >> S[i].second;
    rep(i,M) cin >> T[i].first >> T[i].second;

    sort(ALL(S));
    sort(ALL(T));

    int kr1 = T[0].first - S[0].first;
    int kc1 = T[0].second - S[0].second;

    int kr2 = T[M - 1].first - S[N - 1].first;
    int kc2 = T[M - 1].second - S[N - 1].second;

    map<pair<int,int>,int> m;
    rep(i,M) m[{T[i].first,T[i].second}] = 1;

    map<pair<int,int>,int> chk;
    rep(j,N){
        chk[{S[j].first + kr1,S[j].second + kc1}] = 1;
        chk[{S[j].first + kr2,S[j].second + kc2}] = 1;
    }

    bool FLG = true;
    rep(j,N){
        if(m[{S[j].first + kr1,S[j].second + kc1}] != 1) FLG = false;
        if(m[{S[j].first + kr2,S[j].second + kc2}] != 1) FLG = false;
    }

    rep(j,M) if(chk[{T[j].first,T[j].second}] != 1) FLG = false;

    if(FLG){
        cout << 2 << endl;
        cout << kr1 << " " << kc1 << endl;
        cout << kr2 << " " << kc2 << endl;
        return 0;
    }

    /*rep(i,M){
        int kr = T[i].first - S[0].first;
        int kc = T[i].second - S[0].second;

        bool flg = true;
        rep(j,N){
            if(m[{S[j].first + kr1,S[j].second + kc1}] != 1) flg = false;
            if(m[{S[j].first + kr,S[j].second + kc}] != 1) flg = false;
            if(!flg) break;
        }

        if(!flg) continue;

        map<pair<int,int>,int> chk;
        rep(j,N){
            chk[{S[j].first + kr1,S[j].second + kc1}] = 1;
            chk[{S[j].first + kr,S[j].second + kc}] = 1;
        }

        bool f = true;
        rep(j,M){
            if(chk[{T[j].first,T[j].second}] != 1) f = false;
        }

        if(f){
            cout << 2 << endl;
            cout << kr1 << " " << kc1 << endl;
            cout << kr << " " << kc << endl;
            return 0;
        }
    }*/

    cout << -1 << endl; 
}