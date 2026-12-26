#include<bits/stdc++.h>
#include<atcoder/fenwicktree>
using namespace std;
using ll = long long;

// 点の座標を左辺、クエリの座標を右辺として比較する。
enum class Cmp { LT, LE, GT, GE }; // <, <=, >, >=

// 二次元優越数え上げ。p は N 個の点 (x,y)、query は Q 個の基準点 (X,Y)。
// x cx X かつ y cy Y を満たす点の個数を、クエリの入力順に返す。
// 既定は x <= X かつ y <= Y。重複点は別々に数え、自分自身も条件次第で含む。
// 入力は変更しない。時間 O((N+Q) log(N+Q))、空間 O(N+Q)。
vector<ll> count_2d(const vector<pair<ll,ll>>& p,const vector<pair<ll,ll>>& query,
                    Cmp cx = Cmp::LE,Cmp cy = Cmp::LE){
    int N = p.size();
    int Q = query.size();
    vector<ll> ans(Q,0);
    if(N == 0 || Q == 0) return ans;

    // 点の y 座標だけを圧縮する。クエリの Y は配列に含まれなくてもよい。
    vector<ll> ys;
    for(auto point : p) ys.push_back(point.second);
    sort(ys.begin(),ys.end());
    ys.erase(unique(ys.begin(),ys.end()),ys.end());

    // x が小さい側を数えるときは左から、大きい側なら右から走査する。
    vector<pair<ll,ll>> points = p;
    vector<pair<ll,int>> order(Q);
    for(int i = 0;i < Q;i++) order[i] = {query[i].first,i};
    if(cx == Cmp::LT || cx == Cmp::LE){
        sort(points.begin(),points.end());
        sort(order.begin(),order.end());
    }
    else{
        sort(points.rbegin(),points.rend());
        sort(order.rbegin(),order.rend());
    }

    int M = ys.size();
    atcoder::fenwick_tree<ll> bit(M);
    int i = 0;
    for(auto q : order){
        ll X = q.first;
        int id = q.second;
        ll Y = query[id].second;
        // 条件を満たさない最初の点で止める。等号は LE と GE だけで許す。
        while(i < N){
            ll x = points[i].first;
            if(cx == Cmp::LT && x >= X) break;
            if(cx == Cmp::LE && x > X) break;
            if(cx == Cmp::GT && x <= X) break;
            if(cx == Cmp::GE && x < X) break;
            int y = lower_bound(ys.begin(),ys.end(),points[i].second) - ys.begin();
            bit.add(y,1);
            i++;
        }

        // lower_bound は y < Y と y >= Y、upper_bound は y <= Y と y > Y の境界。
        if(cy == Cmp::LT || cy == Cmp::GE){
            int k = lower_bound(ys.begin(),ys.end(),Y) - ys.begin();
            if(cy == Cmp::LT) ans[id] = bit.sum(0,k);
            else ans[id] = bit.sum(k,M);
        }
        else{
            int k = upper_bound(ys.begin(),ys.end(),Y) - ys.begin();
            if(cy == Cmp::LE) ans[id] = bit.sum(0,k);
            else ans[id] = bit.sum(k,M);
        }
    }
    return ans;
}

// 使用例（main 内）。左上は x < X かつ y > Y。境界を含めるなら LE, GE。
/*
    int N,Q;
    cin >> N >> Q;
    vector<pair<ll,ll>> p(N),query(Q);
    for(int i = 0;i < N;i++) cin >> p[i].first >> p[i].second;
    for(int i = 0;i < Q;i++) cin >> query[i].first >> query[i].second;
    auto ans = count_2d(p,query,Cmp::LT,Cmp::GT);
    for(ll x : ans) cout << x << '\n';
*/
