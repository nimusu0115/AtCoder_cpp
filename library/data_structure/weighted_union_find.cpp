#include<bits/stdc++.h>
using namespace std;
using ll = long long;

// potential[y]-potential[x]=wという制約を管理する。ならしO(alpha(N))。
// 各保存差分・問い合わせ結果はlong longに収まること。
struct WeightedUnionFind{
    vector<int> parent; // 根では負の集合サイズ
    vector<ll> delta; // 自分のpotential - 親のpotential
    explicit WeightedUnionFind(int N) : parent(N,-1),delta(N,0){}
    int root(int x){
        if(parent[x] < 0) return x;
        int p = parent[x];
        int r = root(p); // サイズ併合により再帰深さO(log N)。
        delta[x] += delta[p];
        return parent[x] = r;
    }
    ll weight(int x){
        root(x);
        return delta[x];
    }
    bool same(int x,int y){
        return root(x) == root(y);
    }
    int size(int x){
        return -parent[root(x)];
    }
    // 非連結ならnullopt、連結ならpotential[y]-potential[x]。
    optional<ll> diff(int x,int y){
        if(!same(x,y)) return nullopt;
        return delta[y] - delta[x];
    }
    // 制約を追加。既存制約と矛盾するとfalse（制約内容は変更しない）。
    bool unite(int x,int y,ll w){
        int rx = root(x);
        int ry = root(y);
        // 根同士の差を求める途中だけ ll を超えることがある。
        __int128 difference = w;
        difference += delta[x];
        difference -= delta[y];
        if(rx == ry) return difference == 0;
        if(parent[rx] > parent[ry]){
            swap(rx,ry);
            difference = -difference;
        }
        parent[rx] += parent[ry];
        parent[ry] = rx;
        delta[ry] = difference;
        return true;
    }
};
