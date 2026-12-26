// 提出時は geometry/count_2d.cpp の内容を main の前に貼る。
#include "../geometry/count_2d.cpp"

int main(){
    // 1. 原点から見た四方向。右が x 正、上が y 正。軸上の点は除く。
    vector<pair<ll,ll>> p = {{-2,1},{1,2},{1,2},{-1,-1},{2,-1},{0,3},{3,0}};
    vector<pair<ll,ll>> query = {{0,0}};
    auto left_up = count_2d(p,query,Cmp::LT,Cmp::GT);
    auto right_up = count_2d(p,query,Cmp::GT,Cmp::GT);
    auto left_down = count_2d(p,query,Cmp::LT,Cmp::LT);
    auto right_down = count_2d(p,query,Cmp::GT,Cmp::LT);
    assert(left_up[0] == 1 && right_up[0] == 2);
    assert(left_down[0] == 1 && right_down[0] == 1);

    // 2. [l,r] を含む区間 [L,R] の個数。L <= l かつ R >= r。
    vector<pair<ll,ll>> intervals = {{1,5},{2,4},{2,6},{4,7}};
    vector<pair<ll,ll>> ranges = {{2,4},{1,6},{4,5}};
    auto ans = count_2d(intervals,ranges,Cmp::LE,Cmp::GE);
    assert((ans == vector<ll>{3,0,3}));

    // 3. 転倒数。各 i について j < i かつ A[j] > A[i] を数える。
    vector<ll> A = {3,1,2,1};
    int N = A.size();
    vector<pair<ll,ll>> points(N);
    for(int i = 0;i < N;i++) points[i] = {i,A[i]};
    auto cnt = count_2d(points,points,Cmp::LT,Cmp::GT);
    ll inversions = accumulate(cnt.begin(),cnt.end(),0LL);
    assert(inversions == 4);
}
