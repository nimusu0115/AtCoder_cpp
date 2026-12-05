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
    string S;
    cin >> S;

    vector<ll> R(N,0);
    map<char,int> m;
    ll p = 0;
    rep(i,N){
        if(i != 0) m[S[i - 1]]--;
        while(p < N){
            if(m['A'] == 0 || m['B'] == 0 || m['C'] == 0){
                m[S[p]]++;
                p++;
            }
            else break;
        }
        R[i] = p;
    }

    //rep(i,N) cout << R[i] << endl;

    int l,r;
    vector<int> cnt(3,0);
    rep(i,N){
        if(S[i] == 'A') cnt[0]++;
        if(S[i] == 'B') cnt[1]++;
        if(S[i] == 'C') cnt[2]++;
        if(cnt[0] > 0 && cnt[1] > 0 && cnt[2] > 0){
            l = i;
            break;
        }
    }

    cnt[0] = 0;
    cnt[1] = 0;
    cnt[2] = 0;
    rrep(i,N){
        if(S[i] == 'A') cnt[0]++;
        if(S[i] == 'B') cnt[1]++;
        if(S[i] == 'C') cnt[2]++;
        if(cnt[0] > 0 && cnt[1] > 0 && cnt[2] > 0){
            r = i;
            break;
        }
    }

    ll ans = 0;

    rep(i,N){
        if(i <= l) continue;
        if(R[i] > r) continue;
        ans += r - R[i] + 1;
    }

    cout << ans << endl;
}