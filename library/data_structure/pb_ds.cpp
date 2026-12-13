#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/pb_ds/trie_policy.hpp>
#include<ext/pb_ds/priority_queue.hpp>
using namespace std;

// 順序統計木。挿入・削除・順位取得は O(log N)。
// order_of_key(x) は x 未満の個数、find_by_order(k) は昇順で
// 0-indexed の k 番目のイテレータ（範囲外なら end()）。
// 重複を扱うときは ordered_set<pair<T,int>> に {値,固有ID} を入れる。
template<class T>
using ordered_set = __gnu_pbds::tree<T,__gnu_pbds::null_type,less<T>,
    __gnu_pbds::rb_tree_tag,__gnu_pbds::tree_order_statistics_node_update>;

// 座標圧縮なしで転倒数を求める。時間 O(N log N)、空間 O(N)。
template<class T>
long long inversion_count_pbds(const vector<T>& a){
    ordered_set<pair<T,size_t>> s;
    long long res = 0;
    for(size_t i = 0;i < a.size();i++){
        // 既存の同値要素はすべて ID が i 未満なので、順位に含まれる。
        res += i - s.order_of_key({a[i],i});
        s.insert({a[i],i});
    }
    return res;
}

// ハッシュ表。前者はオープンアドレス法、後者はチェイン法。
template<class K,class V,class Hash = std::hash<K>>
using gp_hash_table = __gnu_pbds::gp_hash_table<K,V,Hash>;

template<class K,class V,class Hash = std::hash<K>>
using cc_hash_table = __gnu_pbds::cc_hash_table<K,V,Hash>;

// 文字列集合。prefix_range(p) は p で始まる文字列の半開区間を返す。
using prefix_trie = __gnu_pbds::trie<string,__gnu_pbds::null_type,
    __gnu_pbds::trie_string_access_traits<>,__gnu_pbds::pat_trie_tag,
    __gnu_pbds::trie_prefix_search_node_update>;

// push の戻り値 h で要素を指定し、modify(h,x) や erase(h) が使える。
// 削除した要素の h は再利用不可。既定は最大値優先。
template<class T,class Compare = less<T>>
using pairing_heap = __gnu_pbds::priority_queue<T,Compare,__gnu_pbds::pairing_heap_tag>;
