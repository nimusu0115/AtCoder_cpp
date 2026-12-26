#include<bits/stdc++.h>
#include<atcoder/fenwicktree>
using namespace std;
using ll = long long;

// 平面走査 + BIT。固定された N 個の点に対する Q 個の矩形和をまとめて求める。
// 時間 O((N+Q) log(N+Q))、空間 O(N+Q)。座標圧縮込み。
struct PlaneSweep{
    struct Point{
        ll x,y,w;
        bool operator<(const Point& p) const{
            return x < p.x;
        }
    };
    struct Event{
        ll x,d,u;
        int id,sign;
        bool operator<(const Event& e) const{
            return x < e.x;
        }
    };
    vector<Point> points;
    vector<Event> events;
    int Q = 0;

    // 点 (x,y) を追加する。重みを省略すると点数を数える。重複可。
    void add(ll x,ll y,ll w = 1){
        points.push_back({x,y,w});
    }

    // [l,r) × [d,u) の和は、x < r の和から x < l の和を引く。
    // 制限しない側は -inf, inf を渡す。全座標が [-inf,inf) に入る値を使う。
    // sweep.query(-inf,X,-inf,Y); // x < X かつ y < Y
    // sweep.query(-inf,X,Y,inf);  // x < X かつ y >= Y
    // sweep.query(l,r,-inf,inf);  // l <= x < r、y は自由
    int query(ll l,ll r,ll d,ll u){
        assert(l <= r && d <= u);
        int id = Q++;
        events.push_back({l,d,u,id,-1});
        events.push_back({r,d,u,id,1});
        return id;
    }

    // 登録した全点を対象に、クエリの登録順で答えを返す。
    vector<ll> run(){
        vector<ll> Y;
        for(auto p : points) Y.push_back(p.y);
        sort(Y.begin(),Y.end());
        Y.erase(unique(Y.begin(),Y.end()),Y.end());
        sort(points.begin(),points.end());
        sort(events.begin(),events.end());

        atcoder::fenwick_tree<ll> bit(Y.size());
        vector<ll> ans(Q,0);
        int i = 0;
        for(auto e : events){
            // 境界上の点はまだ加えない。BIT には x < e.x の点だけが入る。
            while(i < (int)points.size() && points[i].x < e.x){
                int y = lower_bound(Y.begin(),Y.end(),points[i].y) - Y.begin();
                bit.add(y,points[i].w);
                i++;
            }
            int d = lower_bound(Y.begin(),Y.end(),e.d) - Y.begin();
            int u = lower_bound(Y.begin(),Y.end(),e.u) - Y.begin();
            ans[e.id] += e.sign * bit.sum(d,u);
        }
        return ans;
    }
};

// main() 用の使用例。入力は N Q、続いて N 行の x y、Q 行の l r d u。
/*
    int N,Q;
    cin >> N >> Q;
    PlaneSweep sweep;
    for(int i = 0;i < N;i++){
        ll x,y;
        cin >> x >> y;
        sweep.add(x,y);
    }
    for(int i = 0;i < Q;i++){
        ll l,r,d,u;
        cin >> l >> r >> d >> u;
        sweep.query(l,r,d,u);
    }
    auto ans = sweep.run();
    for(ll x : ans) cout << x << '\n';
*/
