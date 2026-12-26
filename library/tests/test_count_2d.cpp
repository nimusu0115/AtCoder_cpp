#include "../geometry/count_2d.cpp"

using Points = vector<pair<ll,ll>>;
const Cmp ops[] = {Cmp::LT,Cmp::LE,Cmp::GT,Cmp::GE};

bool matches(ll a,ll b,Cmp op){
    if(op == Cmp::LT) return a < b;
    if(op == Cmp::LE) return a <= b;
    if(op == Cmp::GT) return a > b;
    return a >= b;
}

void check(const Points& p,const Points& query){
    Points original = p,queries = query;
    for(Cmp cx : ops){
        for(Cmp cy : ops){
            vector<ll> expected(query.size());
            for(int i = 0;i < (int)query.size();i++){
                for(auto point : p){
                    if(matches(point.first,query[i].first,cx) &&
                       matches(point.second,query[i].second,cy)) expected[i]++;
                }
            }
            assert(count_2d(p,query,cx,cy) == expected);
            if(cx == Cmp::LE && cy == Cmp::LE) assert(count_2d(p,query) == expected);
            assert(p == original && query == queries);
        }
    }
}

int main(){
    check({},{});
    check({},{{1,2}});
    check({{1,2}},{});
    Points extremes;
    vector<ll> values = {LLONG_MIN,LLONG_MIN+1,-1,0,1,LLONG_MAX-1,LLONG_MAX};
    for(ll x : values){
        for(ll y : values) extremes.push_back({x,y});
    }
    check(extremes,extremes);

    mt19937 rng(231);
    uniform_int_distribution<int> coord(-4,4);
    for(int trial = 0;trial < 500;trial++){
        Points p(rng() % 40),query(rng() % 40);
        for(auto& point : p) point = {2 * coord(rng),2 * coord(rng)};
        for(auto& q : query) q = {coord(rng),coord(rng)};
        check(p,query);
        check(p,p);
    }

    Points same(200000,{LLONG_MIN,LLONG_MAX});
    for(Cmp cx : ops){
        for(Cmp cy : ops){
            ll expected = 0;
            if(matches(0,0,cx) && matches(0,0,cy)) expected = same.size();
            assert(count_2d(same,same,cx,cy) == vector<ll>(same.size(),expected));
        }
    }
    cout << "count_2d: all 16 comparisons, 500 trials, extremes and duplicates passed\n";
}
