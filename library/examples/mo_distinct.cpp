// 提出時は Mo と CoordinateCompression をこの構造体の前に貼る。
#include "../techniques/mo.cpp"
#include "../techniques/coordinate_compression.cpp"

// 区間内の異なる値の個数。問題に合わせてこの構造体を書き換える。
struct Distinct{
    const vector<int>& A;
    vector<int> cnt;
    int kinds = 0;

    Distinct(const vector<int>& A,int M) : A(A),cnt(M,0){}

    void add(int i){
        int x = A[i];
        if(cnt[x] == 0) kinds++;
        cnt[x]++;
    }
    void erase(int i){
        int x = A[i];
        cnt[x]--;
        if(cnt[x] == 0) kinds--;
    }
    int answer() const{
        return kinds;
    }
};

// 入力は N Q、配列 A、続いて Q 個の閉区間 [l,r]（1始まり）。
int main(){
    int N,Q;
    if(!(cin >> N >> Q)) return 0;
    vector<long long> A(N);
    for(int i = 0;i < N;i++) cin >> A[i];

    CoordinateCompression<long long> cc(A);
    vector<int> B = cc.compress(A);
    Mo mo(N);
    for(int i = 0;i < Q;i++){
        int l,r;
        cin >> l >> r;
        mo.add(l - 1,r); // 0始まりの半開区間へ変換
    }

    auto ans = mo.run(Distinct(B,cc.size()));
    for(int i = 0;i < Q;i++) cout << ans[i] << '\n';
}
