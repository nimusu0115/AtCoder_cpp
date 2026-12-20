// 提出時は right_sum_at_most を main より前に貼る。
#include "../techniques/two_pointers.cpp"

// 非負配列Aで、区間和がK以下の空でない連続部分配列の個数を求める。
// 入力: N K、続いてAのN要素。計算量O(N)。
int main(){
    int N;
    ll K;
    if(!(cin >> N >> K)) return 0;
    vector<ll> A(N);
    for(int i = 0;i < N;i++) cin >> A[i];

    auto R = right_sum_at_most(A,K);
    // 左端 l に対して、右端は l+1 から R[l] まで選べる。
    ll ans = 0;
    for(int l = 0;l < N;l++) ans += R[l] - l;
    cout << ans << endl;
}
