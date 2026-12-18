#include "../data_structure/fenwick_tree.cpp"

void check(const vector<ll>& a,ll R){
    ll expected = 0;
    for(int j = 0;j < (int)a.size();j++){
        for(int i = 0;i < j;i++){
            if(a[j] - a[i] > R) expected++;
        }
    }
    assert(generalized_inversion_count(a,R) == expected);
}

int main(){
    vector<int> a = {3,1,2,1};
    assert(generalized_inversion_count(a,0) == 1);
    assert(generalized_inversion_count(a,1) == 0);
    check({},0);
    const ll M = 1LL << 60;
    check({-M,0,M,-M},M);
    check({-M,0,M,-M},-M);

    mt19937 rng(484);
    uniform_int_distribution<int> value(-5,5);
    for(int trial = 0;trial < 5000;trial++){
        vector<ll> b(rng() % 25);
        for(ll& x : b) x = value(rng);
        ll R = value(rng);
        check(b,R);
    }
    vector<ll> zeros(300001,0);
    assert(generalized_inversion_count(zeros,0) == 0);
    assert(generalized_inversion_count(zeros,-1) == 300001LL * 300000 / 2);
}
