#include<bits/stdc++.h>
#include <atcoder/modint>
using namespace std;

// n 個から k 個を選ぶ組合せの数 nCk を素数 mod で求める。
// n が小さく何度も求めるなら Combination、n が大きく k が小さいなら LargeCombination。
// using mint = atcoder::modint998244353; を定義して使う。
template<class Mint>
struct Combination{
    vector<Mint> fac;  // fac[i]  = i!
    vector<Mint> finv; // finv[i] = 1 / i!（mod 上の逆元）

    // max_n は使う n の最大値。0 <= max_n < mod とし、構築後は mod を変えない。
    // 前計算 O(max_n + log mod)、メモリ O(max_n)。
    explicit Combination(int max_n){
        assert(0 <= max_n && max_n < Mint::mod());
        fac.resize(max_n + 1);
        finv.resize(max_n + 1);

        fac[0] = 1;
        for(int i = 1;i <= max_n;i++){
            fac[i] = fac[i - 1] * i;
        }

        // max_n! の逆元だけを求め、1 / (i-1)! = i / i! で小さい方へ戻る。
        finv[max_n] = fac[max_n].inv();
        for(int i = max_n;i > 0;i--){
            finv[i - 1] = finv[i] * i;
        }
    }

    // nCk = n! / (k! * (n-k)!) を O(1) で返す。選べない場合は0。
    Mint com(int n,int k) const{
        if(n < 0 || k < 0 || k > n) return 0;
        assert(n < (int)fac.size());
        return fac[n] * finv[k] * finv[n - k];
    }
};
/*
int main(){
    int H,W;
    cin >> H >> W;

    Combination<mint> comb(1000000);
    mint ans = comb.com(100000,50000);
    cout << ans.val() << endl;
}
*/

// n が大きいときの nCk。n は mod 以上でもよい。mod は素数。
template<class Mint>
struct LargeCombination{
    vector<Mint> finv; // finv[i] = 1 / i!

    // 0 <= max_k < mod。前計算 O(max_k + log mod)、メモリ O(max_k)。
    explicit LargeCombination(int max_k){
        assert(0 <= max_k && max_k < Mint::mod());
        finv.resize(max_k + 1);
        Mint fact = 1;
        for(int i = 1;i <= max_k;i++) fact *= i;

        finv[max_k] = fact.inv();
        for(int i = max_k;i > 0;i--){
            finv[i - 1] = finv[i] * i;
        }
    }

    // nCk = n * (n-1) * ... * (n-k+1) / k!
    // nCk = nC(n-k) を利用し、1回 O(min(k,n-k))。
    Mint com(long long n,long long k) const{
        if(n < 0 || k < 0 || k > n) return 0;
        k = min(k,n - k);
        assert(k < (int)finv.size());
        Mint ans = 1;
        for(int i = 0;i < k;i++) ans *= n - i;
        return ans * finv[k];
    }
};
/*
using mint = atcoder::modint998244353;

int main(){
    ll N;
    int M;
    cin >> N >> M;
    LargeCombination<mint> comb(M + 10);
    cout << comb.com(N,M).val() << endl;
}
*/
