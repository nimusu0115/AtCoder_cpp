#include "../techniques/mo.cpp"
#include "../techniques/offline_bit.cpp"

// 同じ値を持つ添字の組 i < j を数える。添字の二重追加・削除も検査する。
struct EqualPairs{
    const vector<int>& A;
    vector<int> cnt;
    vector<bool> active;
    long long pairs = 0;

    EqualPairs(const vector<int>& A) : A(A),cnt(10),active(A.size()){}
    void add(int i){
        assert(!active.at(i));
        active[i] = true;
        pairs += cnt[A[i]];
        cnt[A[i]]++;
    }
    void erase(int i){
        assert(active.at(i));
        active[i] = false;
        cnt[A[i]]--;
        pairs -= cnt[A[i]];
    }
    long long answer() const{
        return pairs;
    }
};

int main(){
    vector<int> empty;
    Mo zero(0);
    assert(zero.run(EqualPairs(empty)).empty());
    zero.add(0,0);
    assert(zero.run(EqualPairs(empty)) == vector<long long>{0});

    mt19937 rng(469);
    for(int trial = 0;trial < 500;trial++){
        int N = rng() % 45;
        int Q = rng() % 100;
        vector<int> A(N);
        for(int& x : A) x = rng() % 10;
        Mo mo(N);
        OfflineBIT bit(N);
        vector<int> kinds;
        vector<long long> expected;
        for(int i = 0;i < Q;i++){
            int l = rng() % (N + 1);
            int r = rng() % (N + 1);
            if(l > r) swap(l,r);
            mo.add(l,r);
            bit.add(l,r);
            kinds.push_back(set<int>(A.begin() + l,A.begin() + r).size());
            long long pairs = 0;
            for(int j = l;j < r;j++){
                for(int k = j + 1;k < r;k++){
                    if(A[j] == A[k]) pairs++;
                }
            }
            expected.push_back(pairs);
        }
        assert(mo.run(EqualPairs(A)) == expected);
        assert(bit.equal_pairs(A) == expected);
        assert(bit.distinct(A) == kinds);
    }

    int N = 200000;
    vector<int> A(N,0);
    Mo mo(N);
    mo.add(N,N);
    mo.add(0,N);
    mo.add(0,0);
    mo.add(0,N);
    long long total = 1LL * N * (N - 1) / 2;
    assert((mo.run(EqualPairs(A)) == vector<long long>{0,total,0,total}));
    OfflineBIT bit(N);
    bit.add(N,N);
    bit.add(0,N);
    bit.add(0,0);
    bit.add(0,N);
    assert((bit.distinct(A) == vector<int>{0,1,0,1}));
    assert((bit.equal_pairs(A) == vector<long long>{0,total,0,total}));
}
