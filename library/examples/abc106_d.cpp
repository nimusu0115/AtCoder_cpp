// ABC106 D - AtCoder Express 2
// https://atcoder.jp/contests/abc106/tasks/abc106_d
#include "../geometry/count_2d.cpp"

int main(){
    int N,M,Q;
    cin >> N >> M >> Q;
    vector<pair<ll,ll>> train(M),query(Q);
    for(int i = 0;i < M;i++) cin >> train[i].first >> train[i].second;
    for(int i = 0;i < Q;i++) cin >> query[i].first >> query[i].second;

    // [p,q] に含まれる列車 [L,R] は L >= p かつ R <= q。
    auto ans = count_2d(train,query,Cmp::GE,Cmp::LE);
    for(ll x : ans) cout << x << '\n';
}
