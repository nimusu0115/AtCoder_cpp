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

    int tariru = 0,tarinai = N;

    while(tarinai - tariru > 1){
        int m = (tariru + tarinai) / 2;
        cout << '?' << " " << 1 << " " << m << " " << 1 << " " << N << endl;
        int T;
        cin >> T;

        if(T == m - 1) tarinai = m;
        if(T == m) tariru = m;
    }

    int x = tarinai;

    tariru = 0,tarinai = N;

    while(tarinai - tariru > 1){
        int m = (tariru + tarinai) / 2;
        cout << '?' << " " << 1 << " " << N << " " << 1 << " " << m << endl;
        int T;
        cin >> T;

        if(T == m - 1) tarinai = m;
        if(T == m) tariru = m;
    }

    int y = tarinai;

    cout << "!" << " " << x << " " << y << endl; 
}