#include "../data_structure/pb_ds.cpp"

int main(){
    ordered_set<int> s;
    set<int> ref;
    mt19937 rng(1234);
    for(int i = 0;i < 3000;i++){
        int x = rng() % 100;
        if(rng() % 2){
            s.insert(x);
            ref.insert(x);
        }else{
            s.erase(x);
            ref.erase(x);
        }
        assert(s.order_of_key(x) == (size_t)distance(ref.begin(),ref.lower_bound(x)));
        size_t k = 0;
        for(int y : ref){
            auto it = s.find_by_order(k);
            assert(it != s.end() && *it == y);
            k++;
        }
        assert(s.find_by_order(k) == s.end());
    }

    gp_hash_table<int,int> gp;
    cc_hash_table<int,int> cc;
    for(int i = 0;i < 1000;i++){
        gp[i % 100]++;
        cc[i % 100]++;
    }
    for(int i = 0;i < 100;i++){
        assert(gp[i] == 10 && cc[i] == 10);
    }

    prefix_trie t;
    t.insert("ab");
    t.insert("abc");
    t.insert("ac");
    t.insert("ab");
    auto range = t.prefix_range("ab");
    assert(vector<string>(range.first,range.second) == vector<string>({"ab","abc"}));
    range = t.prefix_range("z");
    assert(range.first == range.second);

    pairing_heap<int> q;
    auto h = q.push(2);
    q.push(5);
    q.modify(h,8);
    assert(q.top() == 8);
    q.modify(h,1);
    assert(q.top() == 5);
    q.erase(h);
    assert(q.size() == 1 && q.top() == 5);
}
