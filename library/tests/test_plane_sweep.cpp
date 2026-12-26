#include "../geometry/plane_sweep.cpp"

int main(){
    const ll inf = 1LL << 60;
    PlaneSweep sweep;
    assert(sweep.run().empty());
    sweep.query(0,2,0,2);
    assert(sweep.run() == vector<ll>{0});
    sweep.add(0,0);
    sweep.add(0,0);
    sweep.add(2,1);
    sweep.add(1,2);
    sweep.query(-inf,2,0,2);
    sweep.query(0,0,0,2);
    sweep.query(0,2,1,1);
    sweep.query(0,3,0,3);
    assert((sweep.run() == vector<ll>{2,2,0,0,4}));

    PlaneSweep wide;
    wide.add(-inf,0);
    wide.add(0,-inf);
    wide.add(inf - 1,inf - 1);
    wide.query(-inf,0,0,inf);
    wide.query(0,inf,-inf,inf);
    wide.query(-inf,inf,-inf,inf);
    assert((wide.run() == vector<ll>{1,2,3}));

    mt19937 rng(489);
    uniform_int_distribution<int> coord(-6,6);
    for(int trial = 0;trial < 500;trial++){
        PlaneSweep s;
        int N = rng() % 40;
        vector<ll> X(N),Y(N),W(N);
        for(int i = 0;i < N;i++){
            X[i] = coord(rng);
            Y[i] = coord(rng);
            W[i] = coord(rng) * 1000000000LL;
            s.add(X[i],Y[i],W[i]);
        }
        vector<ll> expected;
        for(int j = 0;j < 50;j++){
            int l = coord(rng),r = coord(rng);
            int d = coord(rng),u = coord(rng);
            if(l > r) swap(l,r);
            if(d > u) swap(d,u);
            bool prefix = rng() % 2;
            int id = s.query(prefix ? -inf : l,r,d,u);
            assert(id == j);
            ll sum = 0;
            for(int i = 0;i < N;i++){
                if(!prefix && X[i] < l) continue;
                if(X[i] < r && d <= Y[i] && Y[i] < u) sum += W[i];
            }
            expected.push_back(sum);
        }
        assert(s.run() == expected);
    }
}
