#include "../data_structure/fenwick_tree.cpp"

void check(const vector<ll>& a,__int128 L,__int128 R){
    ll expected = 0;
    for(int j = 0;j < (int)a.size();j++){
        for(int i = 0;i < j;i++){
            __int128 d = (__int128)a[j] - a[i];
            if(L <= d && d <= R) expected++;
        }
    }
    assert(generalized_inversion_count(a,L,R) == expected);
}

int main(){
    vector<int> a = {3,1,2,1};
    const __int128 limit = (__int128)LLONG_MAX - LLONG_MIN;
    assert(generalized_inversion_count(a,-limit,-1) == inversion_count(a));
    assert(generalized_inversion_count(a,0,0) == 1);
    assert(generalized_inversion_count(a,1,2) == 1);
    check({},0,0);
    check({LLONG_MIN,LLONG_MAX,0,LLONG_MIN},LLONG_MIN,LLONG_MAX);
    check({LLONG_MIN,LLONG_MAX},limit,limit);
    check({LLONG_MAX,LLONG_MIN},-limit,-limit);
    check({0,1},limit + 1,limit + 2);

    mt19937 rng(484);
    uniform_int_distribution<int> value(-5,5);
    for(int trial = 0;trial < 5000;trial++){
        vector<ll> b(rng() % 25);
        for(ll& x : b) x = value(rng);
        ll L = value(rng);
        ll R = value(rng);
        check(b,L,R);
    }
    vector<ll> zeros(300001,0);
    assert(generalized_inversion_count(zeros,0,0) == 300001LL * 300000 / 2);
}
