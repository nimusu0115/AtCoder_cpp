// ABC231 F - Jealous Two
// https://atcoder.jp/contests/abc231/tasks/abc231_f
#include "../geometry/count_2d.cpp"

int main(){
    int N;
    cin >> N;
    vector<pair<ll,ll>> p(N);
    for(int i = 0;i < N;i++) cin >> p[i].first;
    for(int i = 0;i < N;i++) cin >> p[i].second;

    // 高橋君の品物 i を固定し、A[j] <= A[i] かつ B[j] >= B[i] の j を数える。
    // i == j も有効。座標が同じ品物も区別する。
    auto cnt = count_2d(p,p,Cmp::LE,Cmp::GE);
    cout << accumulate(cnt.begin(),cnt.end(),0LL) << '\n';
}
