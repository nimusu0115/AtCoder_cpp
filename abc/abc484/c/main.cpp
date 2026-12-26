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
    vector<int> A(N),B(N);
    rep(i,N) cin >> A[i];
    rep(i,N) cin >> B[i];

    if(A == B){
        cout << "Yes" << endl;
        return 0;
    }
    rrep(i,N){
        if(A[i] == B[i]){
            A.erase(A.begin() + i);
            B.erase(B.begin() + i);
        }
        else break;
    }

    reverse(ALL(A));
    reverse(ALL(B));
    N = A.size();

    rrep(i,N){
        if(A[i] == B[i]){
            A.erase(A.begin() + i);
            B.erase(B.begin() + i);
        }
        else break;
    }
    N = A.size();

    bool flg1 = true,flg2 = true;
    rep(i,N) if(A[(i + 1) % N] != B[i]) flg1 = false;
    rep(i,N) if(B[(i + 1) % N] != A[i]) flg2 = false;
    if(flg1 || flg2) cout << "Yes" << endl;
    else cout << "No" << endl;
}