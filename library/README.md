# AtCoder C++17 コピー用ライブラリ

必要な `.cpp` の内容を提出コードの `main()` より前へ貼り付ける。自作ヘッダ・バンドル処理は不要。
本体には `main()`・入力処理・可変グローバル状態を置かない。`fenwick_tree.cpp` にはループ用の `rep`・`rrep` を定義している。
`#include <bits/stdc++.h>` と `__int128` を使うのでGNU C++17以降を想定する。

- 頂点・配列は **0-indexed**、区間は **半開区間 `[l,r)`**。
- グラフは隣接リスト。無向辺は両側へ追加する。頂点番号は有効範囲内に限る。
- 木は連結無向木。空木の構築は可能だが、頂点を指定するクエリは非空木のみ。
- `assert` は前提条件の確認用。制約外入力を安全に処理する保証はない。NDEBUGで外れるため、呼び出し側でも条件を確認する。
- 和・積や保存する値は各関数の説明に従って `ll` の範囲に収める。範囲外の入力を実行時に検出する保証はない。
- [fenwick_tree.cpp](data_structure/fenwick_tree.cpp) は座標圧縮を含み、転倒数までこの1ファイルで使える。BITだけなら `using BIT = FenwickTree;` まででよい。
- [旧22ファイルの調査・新旧API対応](MIGRATION.md)、[検証結果・未実装項目](VALIDATION.md)。

```text
library/
  graph/           探索・極大木・二部グラフ判定・最短路・SCC・DAG・最小全域森・Lowlink
  tree/            基本情報・直径・LCA・Euler Tour・HLD・全方位木DP
  data_structure/  UF・重み付きUF・Fenwick（BIT）・転倒数・RMQ・Sparse Table・GNU pb_ds
  math/            篩・累乗・逆元・拡張GCD・二項係数・桁操作
  string/          Manacher・ACL Z-algorithm
  geometry/        偏角・軸平行矩形/直方体・平面走査・二次元優越数え上げ
  dp/              LIS・LCS・編集距離・問題固有の桁DP例
  techniques/      マージソートによる転倒数・圧縮・尺取り・Mo's Algorithm・オフラインBIT・累積和・いもす
  game/            Nim
  examples/        main付き実行例（提出時は本体を貼り付ける）
  tests/           再現可能なランダム/境界/大規模テスト
```

## 書き方

既存の解答・ライブラリで使っていた書き方に合わせる。
`G`・`N`・`Q`・`pos`・`res`などの名前、`i++`、`for(int i = 0;i < N;i++){` の形式を基本とする。
独立した処理は一行ずつ書き、複数のループや状態更新を一行に詰め込まない。
新規部分のpairの取り出しは `.first/.second`、単純な条件分岐は `if/else` を優先する。
処理の切り出しには通常の関数・テンプレート関数・構造体のメンバ関数を使い、原則ラムダを使わない。
桁DPは状態の意味を添字で読める多次元配列で書く。

## グラフ

`n=頂点数、m=辺数`。`g` は `vector<vector<int>>`、`wg` は下表の重み付き隣接リスト。
空グラフの探索は空配列を返す（この場合のみ始点は参照しない）。

| ファイル / 用途 | API・入力 → 結果 | 時間 / 空間 | 条件・使用例 |
|---|---|---|---|
| [bfs.cpp](graph/bfs.cpp) / 無重み最短路・到達判定 | `bfs(g,s)` → `vector<int>`距離、未到達-1 | O(n+m) / O(n) | 有向/無向可。`auto d=bfs(g,0); bool reachable=d[v]!=-1;` |
| 同上 / 多始点BFS | `multi_source_bfs(G,starts)` → 各頂点への最も近い始点からの距離 | O(n+m+K) / O(n) | startsはvector<int>、Kは始点数。重複可、空なら全-1。有向/無向可。`auto d=multi_source_bfs(G,{0,3});` |
| 同上 / 4近傍グリッド | `grid_bfs(vector<string>,{y,x},wall='#')` → 2D距離 | O(HW) / O(HW) | 長方形。壁/範囲外の始点なら全-1。`auto d=grid_bfs({"..","#."},{0,0});` |
| 同上 / グリッド多始点BFS | `grid_multi_source_bfs(G,starts,wall='#')` → 最も近い始点からの2D距離 | O(HW+K) / O(HW) | startsはvector<pair<int,int>>の{行,列}。壁/範囲外の始点は無視、重複可。有効な始点なしなら全-1。`auto d=grid_multi_source_bfs(G,{{0,0},{2,3}});` |
| [dfs.cpp](graph/dfs.cpp) / 到達・探索木・入出時刻 | `dfs(g,s)` → `DFSResult` | O(n+m) / O(n) | `.parent/.depth/.tin/.tout`は未到達-1。`.preorder/.postorder`は頂点列。根の親-1、深さ0。`auto r=dfs(g,0);` |
| [spanning_tree.cpp](graph/spanning_tree.cpp) / 極大木（全域木） | `auto res = spanning_tree(G,root);` → `SpanningTreeResult` | O(n+m) / O(n) | 無向グラフをBFS。根は既定で0。非連結なら全域森。`res.tree` は隣接リスト、`parent` は親（根は-1）、`depth` は各根からの最短辺数、`roots` は根の一覧。 |
| [bipartite.cpp](graph/bipartite.cpp) / 二部グラフ判定 | `auto res = bipartite(G);` → `BipartiteResult` | O(n+m) / O(n) | 無向・非連結可。`res.ok` が真なら `color[v]` は色（0/1）、`component[v]` は連結成分番号、`cnt[k][c]` は成分 k の色 c の頂点数。偽なら各配列は空。 |
| [shortest_path.cpp](graph/shortest_path.cpp) / Dijkstra | `dijkstra(wg,s)` → `vector<long long>`距離 | O((n+m)log(m+2)) / O(n+m) | `wg[v]`は`pair<int,long long>{to,cost}`。非負辺、有限距離<LLONG_MAX。未到達・表現範囲外はLLONG_MAX。`auto d=dijkstra(wg,0);` |
| 同上 / 0-1 BFS | `zero_one_bfs(g01,s)` → `vector<int>`距離 | O(n+m) / O(n+m) | `g01[v]`は`pair<int,int>{to,0または1}`。未到達-1。`auto d=zero_one_bfs(g01,0);` |
| [scc.cpp](graph/scc.cpp) / 強連結成分 | `scc(g)` → 各頂点の成分ID | O(n+m) / O(n+m) | 反復Kosaraju。IDは0始まり、成分間辺はID昇順。`auto id=scc(g); bool mutual=id[u]==id[v];` |
| [topological_sort.cpp](graph/topological_sort.cpp) / DAG順序 | `topological_sort(g,lexicographical=true)` → 頂点列 | 既定O(m+n log n)、falseならO(n+m) / O(n) | 既定は辞書順最小。閉路なら空配列。空グラフも空配列。`auto order=topological_sort(g,false);` |
| [kruskal.cpp](graph/kruskal.cpp) / 最小全域森 | `kruskal(n,vector<KruskalEdge>)` → `KruskalResult` | O(n+m log(m+1)) / O(n+m) | 辺=`{from,to,cost}`。負辺/自己ループ/多重辺可。`.cost/.edge_ids/.components/.connected()`。`auto r=kruskal(3,{{0,1,2},{1,2,5}});` |
| [lowlink.cpp](graph/lowlink.cpp) / 橋・関節点 | `Lowlink(n,vector<pair<int,int>>)` | 構築O(n+m) / O(n+m) | 無向、非連結/多重辺/自己ループ可。`.bridges`は入力辺ID（DFS帰り順）、`.articulation`は頂点ID昇順。`Lowlink l(3,{{0,1},{1,2}});` |

DFSの `tin/tout` は入る時と出る時の両方で時計を進める。部分木集約には次のEuler Tourを使う。
SCCの相互到達ペア数を求める元の使用例は [examples/scc_pairs.cpp](examples/scc_pairs.cpp) に移した。

## 木

`tree` は `vector<vector<int>>`、根の既定値は0。探索はすべて反復処理。

| ファイル / 用途 | API・入力 → 結果 | 時間 / 空間 | 条件・使用例 |
|---|---|---|---|
| [tree_basics.cpp](tree/tree_basics.cpp) / 根付き木・木DP順序 | `TreeInfo(tree,root=0)` | 構築O(n) / O(n) | `.parent/.depth/.subtree_size/.order`。根の親-1。`TreeInfo t(tree);`、`t.order`の逆順で子から親へDP |
| 同上 / パスの頂点列 | `t.path_vertices(u,v)` → `vector<int>` | 時間・空間ともに O(k)（k は返す頂点数） | 親をたどり、u から v の順で両端を含めて返す。u と v が同じなら `{u}`。 |
| 同上 / 木の重心 | `tree_centroids(tree)` → `vector<int>` | O(n) / O(n) | **TreeInfoもコピー**。重心を頂点番号の昇順で返す。非空木は1個か2個、空木は空配列。`auto centers=tree_centroids(tree);` |
| 同上 / 頂点重み経路和 | `tree_vertex_sums(tree,weights,root=0)` → `vector<long long>` | O(n) / O(n) | **TreeInfoもコピー**。始点を含む。負の重み可、各経路和はlong long内。`auto sums=tree_vertex_sums(tree,weights);` |
| 同上 / 無重み木の直径 | `tree_diameter(tree)` → `TreeDiameter` | O(n) / O(n) | 結果型もコピー。`.from/.to/.length/.path`、lengthは辺数。空木は端点-1・長さ0・空パス。`auto d=tree_diameter(tree);` |
| [lca.cpp](tree/lca.cpp) / 二分ダブリング | `LCA(tree,root=0)` | 構築O(n log n)、問合せO(log n) / O(n log n) | `.query(u,v)`=LCA、`.distance(u,v)`=辺数、`.ancestor(v,k)`=k個上（なければ-1）。k>=0。`LCA l(tree); int a=l.query(u,v);` |
| [euler_tour.cpp](tree/euler_tour.cpp) / 部分木の平坦化 | `EulerTour(tree,root=0)` | 構築O(n)、祖先判定O(1) / O(n) | `.tin/.tout/.order`、部分木`[tin[v],tout[v])`。`e.order[i]`で逆引き。`.is_ancestor(u,v)`。**頂点を一度ずつ並べる方式**で、2n-1の歩行列は生成しない |
| [hld.cpp](tree/hld.cpp) / パス・部分木分解 | `HLD(tree,root=0)` | 構築O(n)、LCA/パスO(log n)、部分木O(1) / O(n) | `.lca(u,v)`、`.path(u,v,edge=false)`、`.subtree(v,edge=false)`。例は後述 |
| 同上 / パスの頂点列 | `hld.path_vertices(u,v)` → `vector<int>` | 時間・空間ともに O(k)（k は返す頂点数） | u から v の順で両端を含む。u と v が同じなら `{u}`。 |
| [rerooting.cpp](tree/rerooting.cpp) / 全方位木DP | `rerooting(g,identity,merge,add_vertex,lift,root=0)` → 全根のDP配列 | 各操作O(1)ならO(n) / O(n) | `g[v]`=`{to,edge_id}`、同じ無向辺の両側は同じID。mergeは結合則・単位元を持つ。可換性不要。例は後述 |

親・木DP順・パスの頂点列には `TreeInfo`。LCAとk個上の祖先なら `LCA`。
部分木区間だけなら `EulerTour`。パス集約も必要なら `HLD`。
これらは独立しており、LCAだけの問題にHLDは不要。HLDはLCAも求められるが、k個上の祖先APIは持たない。

```cpp
// EulerTour本体を貼った後: 部分木の頂点数はtout[v]-tin[v]。
EulerTour e(tree);
vector<long long> flat(tree.size());
for(int v=0; v<(int)tree.size(); ++v) flat[e.tin[v]]=weight[v];
// flat上の[e.tin[v],e.tout[v])をACL fenwick_tree/segtreeで集約する。
```

HLDの `.pos[v]` は頂点→配列位置、`.vertex[i]` はその逆。`.path(u,v)` は **u→vの順序**の `Segment{l,r,reverse}` 列。
`reverse=false` はlからr-1、trueはr-1からlへ読む。可換な和/最小値では向きを無視できる。
非可換な合成では、区間データ構造に正順・逆順の両方を持たせる。[ACL segtreeでアフィン変換を合成する実行例](examples/hld_path.cpp) を参照。

辺重みは **親との辺を子のposへ格納**する。`path(u,v,true)` はLCAを除き、`subtree(v,true)` はvの親辺を除く。
同じ頂点同士の辺パスは空。向きにより辺の作用が変わる場合は、上向き用と下向き用の作用も別途用意する。

全方位木DPの操作:

- `merge(a,b)` は隣接側からの寄与を結合する。結合順は各頂点の隣接リスト順。
- `add_vertex(aggregate,v)` はv自身を追加したDP値を返す。
- `lift(dp,from,to,edge_id)` は辺を通してto側へ渡す寄与を返す。辺重みはedge_idから外部配列を参照できる。
- 戻り値 `[v]` はvを根にしたDP。空木は空配列。探索用rootを変えても結果は変わらない。

[距離総和の実行例](examples/rerooting.cpp) では通常の関数と構造体で演算を指定する。
頂点・辺の重みがすべて1なら `{距離和,頂点数}`、重みを変えると
`{sum(距離×頂点重み),頂点重みの総和}` を全根について計算する。同じ辺IDで辺重みを参照する。
自分を含む部分木の値は `add_vertex`、隣の頂点から見た値への変換は `lift` に書く。
状態はコピー可能な同一型Tで、`merge`・`add_vertex`・`lift` もTを返す。演算の途中も使用型の範囲内に収める。
文字列など操作自体が長さに比例する型では、全体がO(n)になるとは限らない。

## データ構造

| ファイル / 用途 | API・入力 → 結果 | 時間 / 空間 | 条件・使用例 |
|---|---|---|---|
| [union_find.cpp](data_structure/union_find.cpp) / 連結成分 | `UnionFind(n)`、`.root/.unite/.same/.size` | 構築O(n)、操作ならしO(α(n)) / O(n) | 既存API維持。`UnionFind u(3); u.unite(0,1); bool yes=u.same(0,1);`。通常はACL dsu推奨 |
| [weighted_union_find.cpp](data_structure/weighted_union_find.cpp) / ポテンシャル差制約 | `WeightedUnionFind(n)` | 構築O(n)、操作ならしO(α(n)) / O(n) | `.unite(x,y,w)`はp[y]-p[x]=wを追加、矛盾ならfalse。`.diff(x,y)`は`optional<long long>`、非連結はnullopt。`.same/.size/.root/.weight`あり。`u.unite(0,1,7); auto d=u.diff(0,1);` |
| [fenwick_tree.cpp](data_structure/fenwick_tree.cpp) / 点加算・区間和 | `BIT(n)`（`FenwickTree(n)` と同じ）、`.add(i,x)`、`.sum(r)`、`.sum(l,r)` | 構築O(n)、操作O(log n) / O(n) | 和・内部部分和がlong long内。`.lower_bound(x)`はprefix>=xとなる最小添字、なければn（x<=0なら0）。下限探索時は全要素非負。`BIT f(3); f.add(0,4); auto x=f.sum(0,2);` |
| [fenwick_tree.cpp](data_structure/fenwick_tree.cpp) / 転倒数 | `inversion_count(a)` → `i < j` かつ `a[i] > a[j]` の組数（long long） | O(n log n) / O(n) | 座標圧縮込み。負数・重複可。入力は変更しない。`vector<int> a = {3,1,2,1}; auto ans = inversion_count(a); // 4` |
| 同上 / 一般化転倒数（しきい値） | `generalized_inversion_count(a,R)` → `i < j` かつ `a[j] - a[i] > R` の組数（long long） | O(n log n) / O(n) | `a[j]`, `R`, `a[j] - R` が ll に収まること。差が R と等しい組は除く。`vector<int> a = {1,3,4}; auto ans = generalized_inversion_count(a,2); // 1` |
| [pb_ds.cpp](data_structure/pb_ds.cpp) / 順序統計木 | `ordered_set<int> s;`、`s.order_of_key(x)` は x 未満の個数、`s.find_by_order(k)` は昇順 k 番目のイテレータ | 操作 O(log n) / O(n) | 0始まり、範囲外は end()。重複には `ordered_set<pair<int,int>>` に {値,固有ID} を入れる。 |
| 同上 / 転倒数 | `inversion_count_pbds(a)` → long long | O(n log n) / O(n) | 座標圧縮不要。負数・重複可。 |
| 同上 / ハッシュ表 | `gp_hash_table<int,int> freq;` または `cc_hash_table<int,int> freq;` | 検索・更新は平均 O(1) / O(n) | `freq[x]++;`。第3引数でハッシュ関数を指定可能。 |
| 同上 / 前方一致検索 | `prefix_trie t; t.insert("abc"); auto r=t.prefix_range("ab");` | 出力列挙は一致件数に比例（検索・文字列処理を除く） | 文字列集合。一致範囲は `[r.first,r.second)`。 |
| 同上 / 更新可能な優先度付きキュー | `pairing_heap<int> q; auto h=q.push(3); q.modify(h,5); q.erase(h);` | top O(1) / 空間 O(n) | 最小値優先は `pairing_heap<int,greater<int>>`。削除済みの要素のハンドルは無効。 |
| [segment_tree.cpp](data_structure/segment_tree.cpp) / 点代入・区間最小 | `SegmentTree(n)` または `SegmentTree(vector<long long>)` | 構築O(n)、更新/問合せO(log n)、get O(1) / O(n) | `.update(i,x)/.query(l,r)/.get(i)`。初期値と空区間はLLONG_MAX。`SegmentTree s(vector<long long>{3,1}); auto x=s.query(0,2);`。汎用用途はACL segtree |
| [sparse_table.cpp](data_structure/sparse_table.cpp) / 静的区間最小 | `SparseTable<T>(values)`、`.query(l,r)` → T | 構築O(n log n)、問合せO(1) / O(n log n) | 更新不可、比較可能なT、queryは非空区間のみ。空配列で構築可。`SparseTable<int> s(vector<int>{3,1,4}); int x=s.query(1,3);` |

重み付きUFは保存される根・親からの差分、およびdiffの返り値がlong longに収まること。
union by sizeと経路圧縮を使う。UFのrootのみ再帰だが、経路圧縮前でも深さはO(log n)に抑えられる。

## 数学

| ファイル / 用途 | API・入力 → 結果 | 時間 / 空間 | 条件・使用例 |
|---|---|---|---|
| [combination.cpp](math/combination.cpp) / 二項係数 | `Combination<Mint>(max_n)`、`.com(n,k)` → Mint | 構築O(max_n+log mod)、問合せO(1) / O(max_n) | 素数mod、0<=max_n<mod。n<0/k<0/k>nなら0。それ以外はn<=max_n。`Combination<atcoder::modint998244353> c(1000); auto x=c.com(10,3);` |
| 同上 / n が大きい二項係数 | `LargeCombination<Mint>(max_k)`、`.com(n,k)` → Mint | 構築O(max_k+log mod)、問合せO(min(k,n-k)+1) / O(max_k) | n は mod 以上でも可。素数mod、0<=max_k<mod。選べない場合は0。それ以外は min(k,n-k)<=max_k。 |
| [prime.cpp](math/prime.cpp) / 篩・素因数分解 | `Eratosthenes(N)` | 構築O(N log log N) / O(N) | N>=0。`.is_prime(x)` O(1)、`.factorize(x)` O(log x)→`{素因数,指数}`列、`.divisors(x)`→昇順約数（d個ならO(log x+d log d)）。`.primes/.min_factor`も保持。分解は1<=x<=N。`Eratosthenes e(100); auto f=e.factorize(84);` |
| [mod_pow.cpp](math/mod_pow.cpp) / modular累乗・素数逆元 | `modpow(a,b,mod)`、`modinv(a,mod)` → long long | O(log b)、逆元O(log mod) / O(1) | b>=0,mod>=1。逆元は素数mod>=2かつa%mod!=0。負a可、積は128bit。`auto x=modpow(-2,10,998244353);`。一般のmod演算にはACL modint推奨 |
| [extended_gcd.cpp](math/extended_gcd.cpp) / 拡張GCD | `extGCD(a,b,x,y)` → 非負gcd、x/yへ係数出力 | O(log(max(abs(a),abs(b))+1)) / 同じ深さの再帰 | ax+by=g、a=b=0も可。a,bはLLONG_MIN以外。`long long x,y; auto g=extGCD(12,18,x,y);` |
| 同上 / 一次不定方程式 | `solveDiophantine(a,b,c,x,y,g)` → 解の有無 | 同上 | **extGCDもコピー**。解があればax+by=c、g=gcd。選ばれる特殊解がlong long内。a=b=0はc=0のみ解あり。`long long x,y,g; bool ok=solveDiophantine(3,5,1,x,y,g);` |
| [digits.cpp](math/digits.cpp) / 桁数・整数累乗・回文 | `keta(x,base)`→桁数、`pw(a,b)`→整数累乗、`iskaibun(x,base)`→bool、`make_kaibun(x)`→set | 桁数/判定O(log_base(x+1))、累乗O(log b)、生成O(x log(x+1)) | x>=0,base>=2。0は1桁。pwはb>=0・結果long long内、0^0=1。生成は1..xを左半分とする十進回文で、long long内のみ返す。`bool p=iskaibun(121,10); auto s=make_kaibun(100);` |

### 組合せの使い方

n が大きく k が小さい場合は、同じファイルの `LargeCombination` だけを貼る。例えば n が10億、k が100万なら、100万までの逆階乗だけを保存する。

```cpp
using mint = atcoder::modint998244353;
LargeCombination<mint> comb(1000000);
cout << comb.com(1000000000,1000000).val() << endl; // 961724240
```

複数回呼ぶときは各回の `min(k,n-k)` の合計に比例して乗算が増える。n が小さく、何度も問い合わせる場合は次の通常版が便利。

[combination.cpp](math/combination.cpp) の `Combination` を `main` の前に貼る。
前計算の上限は、`comb.com(n,k)` の第1引数に渡す最大の値にする。例えば格子の最短経路なら `H + W - 2` まで必要。

```cpp
using mint = atcoder::modint998244353;
Combination<mint> comb(10);          // ループの外で一度だけ作る
mint ans = comb.com(5,2);            // 10
ans += comb.com(10,3);               // 120 を足す
cout << ans.val() << endl;           // 130
```

法が 1000000007 なら `atcoder::modint1000000007` を使う。`dynamic_modint` は構築後に法を変えない。

## DP

本体は既存と同じmainなしの `.cpp`。必要なファイルだけをmainより前へコピーする。
入力長・添字・長さの結果はintの範囲内とする。比較・コピーをO(1)として下表の計算量を示す。
N、Mはそれぞれの入力長。LCS・編集距離は片方が空なら早期終了する。

| ファイル / 用途 | API・入力 → 結果 | 時間 / 補助空間 | 条件・注意点 |
|---|---|---|---|
| [lis.cpp](dp/lis.cpp) / LISの長さ | `lis_length(vector<T> A,strict=true)` → int | O(N log(N+1)) / O(N) | strict=trueは狭義、falseは広義。Tの`operator<`は狭義弱順序。空列は0。復元用配列は作らない |
| 同上 / LISの復元 | `lis_indices(A,strict=true)` → vector<int> | O(N log(N+1)) / O(N) | **元配列の添字列**を昇順で返す。空列は空配列。最適解の1つで、辞書順最小の保証はない |
| [lcs.cpp](dp/lcs.cpp) / LCSの長さ | `lcs_length(A,B)` → int | O(NM) / O(min(N,M)+1) | 同じ型のstringまたはvector<T>。要素に`operator==`が必要。空列なら0。短い方を列にして1行だけ保持 |
| 同上 / LCSの復元 | `lcs_restore(A,B)` → 入力と同じ型の値の列 | O(NM) / O((N+1)(M+1)) | 空列なら空列。末尾が一致したら採用、不一致でDP値が同点ならA側の末尾を先に捨てる。巨大な入力ではテーブルのメモリに注意 |
| [edit_distance.cpp](dp/edit_distance.cpp) / Levenshtein距離 | `edit_distance(A,B,insert_cost=1,delete_cost=1,replace_cost=1)` → ll | O(NM) / O(min(N,M)+1) | **AからBへの変換**。同じ型のstring/vector<T>、要素に`operator==`が必要。コストは非負、計算途中もll内。入力を入れ替える際は挿入・削除コストも交換。操作列の復元は行わない |

```cpp
vector<int> A = {3,1,2,2,4};
int length = lis_length(A);          // 3: 狭義
int nondecreasing = lis_length(A,false); // 4: 広義
vector<int> indices = lis_indices(A);
vector<int> values;
for(int i : indices) values.push_back(A[i]);

string S = "abcde",T = "ace";
int common_length = lcs_length(S,T); // 3
string common = lcs_restore(S,T);    // "ace"
auto common_values = lcs_restore(vector<int>{1,2,3},vector<int>{2,3,4});
ll distance = edit_distance(S,T);    // 2
ll weighted = edit_distance(S,T,1,2,3); // 挿入1、削除2、置換3
```

LCS・編集距離には文字列リテラルを直接渡さず `string("abc")` のようにstringを渡す。
vectorの要素はコピー可能とする。stringは文字コードのbyte単位で比較する。
最小の使用例は [examples/sequence_dp.cpp](examples/sequence_dp.cpp)。
全方位木DPは既存の [tree/rerooting.cpp](tree/rerooting.cpp) を使う。APIと条件は「木」を参照。
問題固有の桁DPは次の表に記載する。

## 文字列・幾何・その他

| ファイル / 用途 | API・入力 → 結果 | 時間 / 空間 | 条件・使用例 |
|---|---|---|---|
| [manacher.cpp](string/manacher.cpp) / 回文 | `Manacher(string)` | 構築O(n)、判定O(1)、最長探索O(n) / O(n) | `.odd[i]`は文字i中心の半径、`.even[i]`はi-1とiの間の半径。`.is_palindrome(l,r)`、`.longest_palindrome()`→{開始,長さ}（最左優先）、`.radius_at(i)`はダミー入り列上。空文字可。`Manacher m("abba"); bool p=m.is_palindrome(0,4);` |
| [z_algorithm.cpp](string/z_algorithm.cpp) / 接頭辞一致 | ACL `atcoder::z_algorithm(s)` → vector<int> | O(n) / O(n) | 自作再実装なし。z[i]=sとs[i..n)のLCP。非空ならz[0]=n、空なら空。`auto z=atcoder::z_algorithm(string("ababa"));` |
| [count_2d.cpp](geometry/count_2d.cpp) / 二次元優越数え上げ | `count_2d(p,query,cx,cy)` → vector<ll> | O((N+Q) log(N+Q)) / O(N+Q) | x,y 各4種類の比較を独立に指定。既定は両方とも `Cmp::LE`。ACLのfenwick_treeを使用。 |
| [plane_sweep.cpp](geometry/plane_sweep.cpp) / 平面走査＋BIT | `PlaneSweep sweep;`、`add(x,y,w=1)`、`query(l,r,d,u)`、`run()` | O((N+Q) log(N+Q)) / O(N+Q) | N 個の固定点の矩形和を Q 件まとめて計算。負座標・重複点可。ACLのfenwick_treeを使用。[ABC489 E の例](examples/abc489_e.cpp) |
| [angle_sort.cpp](geometry/angle_sort.cpp) / 偏角ソート | `angsort{x,y}`, `cmp`, `cross`, `half`, `eql` | 比較O(1)、ソートO(n log n) / ソートスタックO(log n) | `cmp`はゼロ→正x軸から反時計回り。`eql`は同じ向き。abs(x/y)<=10^18、crossは128bit。**angsort型と補助関数もコピー**。`sort(p.begin(),p.end(),cmp);` |
| [axis_aligned.cpp](geometry/axis_aligned.cpp) / 矩形・直方体 | `Rect{l,r,d,u}`, `Box{x1,x2,y1,y2,z1,z2}`、`intersect/edge_touch/face_touch/point_touch` | 各O(1) / O(1) | 非退化形状、各軸下端<上端。Rectはintersect/edge_touch、Boxは4種類。境界だけの接触はintersect=false。`bool hit=intersect(Rect{0,2,0,2},Rect{1,3,1,3});` |
| 同上 / 共通体積 | `getIntersectionVolume(min1,max1,min2,max2)`、`getIntersectionVolume3(...,min3,max3)` → long long | O(1) / O(1) | 各引数はlong long[3]のxyz。**box_volume_from_widthsもコピー**。座標差・最終体積はlong long内。`long long a[3]={0,0,0},b[3]={2,2,2}; auto v=getIntersectionVolume(a,b,a,b);` |
| [digit_dp.cpp](dp/digit_dp.cpp) / 特定条件の桁DP例 | `count_digit_conditions(S)` → modint998244353 | O(L×2×3×1024×10) / O(2×3×1024) | **汎用桁DPではない**。「使用数字3種類」「桁和が3の倍数」「数字3を含む」のちょうど1つを満たす1..S。先頭0可、空/0は0。`auto x=count_digit_conditions("100");`。実行例はexamples/digit_dp.cpp |
| [inversion_count_merge.cpp](techniques/inversion_count_merge.cpp) / 転倒数 | `inversion_count_merge(a)` → `i < j` かつ `a[i] > a[j]` の組数（long long） | O(n log n) / O(n) | マージソート版。座標圧縮不要。入力は変更しない。`vector<int> a = {3,1,2,1}; auto ans = inversion_count_merge(a); // 4` |
| [coordinate_compression.cpp](techniques/coordinate_compression.cpp) / 座標圧縮 | `CoordinateCompression<T>(a)`、`.get(x)/.compress(a)/.value(i)/.size()` | 構築O(n log n)、get O(log n)、compress O(k log n)、value/size O(1) / O(n) | getの値は元データに存在するもの。`CoordinateCompression<int> c(vector<int>{9,2,9}); int i=c.get(9);` |
| [two_pointers.cpp](techniques/two_pointers.cpp) / 尺取り | `right_sum_at_most(A,K)`、`right_sum_at_least(A,K)` → `vector<int> R` | O(n) / O(n) | 非負の `vector<ll>`。各 l で区間和が K 以下となる最大の r、または K 以上となる最小の r を返す。半開区間 `[l,r)`、空でない解がなければ `R[l] = l`。[個数の求め方](examples/two_pointers.cpp) |
| 同上 / 種類数制限 | `right_distinct_at_most(A,K)` → `vector<int> R` | O(n log(n+1)) / O(n) | 配列・文字列に対応。各 l で異なる値が K 種類以下となる最大の r。解なしは同じく `R[l] = l`。長さは `R[l] - l`。 |
| [mo.cpp](techniques/mo.cpp) / Mo's Algorithm | `Mo mo(N);`、`mo.add(l,r)`、`mo.run(state)` | O(N√Q + Q log(Q+1)) / O(Q) | 配列の更新なし。状態の各操作が O(1) の場合。状態のメモリは別途必要。[区間内の種類数](examples/mo_distinct.cpp) |
| [offline_bit.cpp](techniques/offline_bit.cpp) / 区間内の種類数 | `OfflineBIT bit(N);`、`bit.add(l,r)`、`bit.distinct(A)` → vector<int> | O((N+Q) log(N+1)) / O(N+Q) | ACLのfenwick_treeを使用。配列の更新なし。半開区間 [l,r) の答えを登録順に返す。 |
| 同上 / 同じ値のペア数 | `bit.equal_pairs(A)` → vector<long long> | O((N√N+Q) log(N+1) + Q√N) / O(N+Q) | 出現回数で平方分割。頻出値は累積和、残りはBITで集計。ペア数だけならMo法も使える。 |
| [prefix_sum.cpp](techniques/prefix_sum.cpp) / 累積和 | `PrefixSum(a)`、`.sum(l,r)` → long long | 構築O(n)、問合せO(1) / O(n) | 保存する各prefixと返却値がlong long内。空配列可。`PrefixSum p({2,-1,4}); auto s=p.sum(1,3);` |
| 同上 / 二次元累積和 | `PrefixSum2D(a)`、`.sum(y1,x1,y2,x2)` → long long | 構築O(HW)、問合せO(1) / O(HW) | 長方形。[y1,y2)×[x1,x2)。空vectorは0×0として扱う。保存prefix/返却値はlong long内。`PrefixSum2D p({{1,2},{3,4}}); auto s=p.sum(0,0,2,1);` |
| [imos.cpp](techniques/imos.cpp) / 区間・矩形加算 | `Imos(n)`、`.add(l,r,x)`、`.build()`→vector<long long>。`Imos2D(h,w)`、`.add(y1,x1,y2,x2,x)`、`.build()`→2D配列 | 構築/build O(n)またはO(HW)、add O(1) / 同じ | 差分・累積和の計算途中も含めてlong long内。空区間・空配列可。buildは何度でも可能、その後の追加も可。`Imos im(5); im.add(1,4,2); auto a=im.build();` |
| [nim.cpp](game/nim.cpp) / Nimの勝敗 | `nim(heaps)`、`Knim(heaps,K)` → 先手必勝bool | O(n) / O(1) | 非負long longの山、K>=1。通常Nimと1手1..K個を除くゲーム。全山0ならfalse。`bool win=Knim({3,5},2);` |

### 二次元優越数え上げ

[count_2d.cpp](geometry/count_2d.cpp) を貼り、点 (x,y) を左辺、基準点 (X,Y) を右辺として条件を選ぶ。
`Cmp::LT` は `<`、`Cmp::LE` は `<=`、`Cmp::GT` は `>`、`Cmp::GE` は `>=`。座標の符号反転や ±1 は不要。

```cpp
vector<pair<ll,ll>> p = {{1,3},{2,2},{2,2},{3,1}};
vector<pair<ll,ll>> query = {{2,2},{1,3}};
auto a = count_2d(p,query);                  // x <= X, y <= Y → {2,1}
auto b = count_2d(p,query,Cmp::LT,Cmp::GT); // x < X, y > Y → {1,0}
```

結果はクエリの入力順。重複点は別々に数え、両方の比較が等号を許すときは自分自身も含む。

| 使用例 | x の条件 | y の条件 |
|---|---|---|
| [左上・右上・左下・右下](examples/count_2d.cpp) | 左なら LT、右なら GT | 上なら GT、下なら LT |
| [クエリ区間を含む区間](examples/count_2d.cpp) | L <= l | R >= r |
| [転倒数](examples/count_2d.cpp) | j < i | A[j] > A[i] |
| [ABC106 D](examples/abc106_d.cpp) のクエリ区間に含まれる列車 | L >= p | R <= q |
| [ABC231 F](examples/abc231_f.cpp) の順序付きペア | A[j] <= A[i] | B[j] >= B[i] |

### 平面走査で矩形内の点を数える

点を x の小さい順に BIT に加え、y の範囲で集計する。各クエリは `run()` までに登録した全点を対象とする。

```cpp
const ll inf = 1LL << 60;
PlaneSweep sweep;
sweep.add(1,2);
sweep.add(3,4);
sweep.add(5,2);
sweep.query(1,5,2,5); // 1 <= x < 5, 2 <= y < 5
sweep.query(-inf,4,-inf,4); // x < 4, y < 4
sweep.query(-inf,4,2,inf);  // x < 4, y >= 2
sweep.query(3,inf,-inf,inf); // x >= 3
auto ans = sweep.run(); // {2,1,2,2}
```

全座標が `[-inf,inf)` に収まるように `inf` を選ぶ。普段の `inf = 1<<30` で足りる場合は再定義不要。
`add(x,y,w)` で重みを指定すると合計を返す。`query` の戻り値は `ans` の添字。

### BITでクエリを先読みする例

右端 r ごとにクエリをまとめ、各値の最後の出現位置だけに1を置く。
その位置が l 以上なら、その値は [l,r) に少なくとも1回現れる。

```cpp
vector<int> A = {1,2,1,1,2};
OfflineBIT bit(A.size());
bit.add(0,5);
bit.add(1,4);
bit.add(2,3);
auto kinds = bit.distinct(A);    // {2,2,1}
auto pairs = bit.equal_pairs(A); // {4,1,0}
```

### Mo's Algorithm の使い方

全クエリを先に読めて、区間の端を1つ動かすたびに答えを更新できるときに使う。
[実装例](examples/mo_distinct.cpp) の `Distinct` を問題に合わせて書き換える。

```cpp
Mo mo(N);
rep(i,Q){
    int l,r;
    cin >> l >> r;
    mo.add(l - 1,r); // 1始まりの閉区間 [l,r] を0始まりの半開区間に変換
}
auto ans = mo.run(Distinct(B,cc.size())); // B は座標圧縮後の配列
rep(i,Q) cout << ans[i] << '\n';
```

- 空区間から始め、`add(i)` で添字 i を追加し、`erase(i)` で削除する。`answer()` は現在の答えを値で返す。
- `ans[i]` は i 番目に登録した区間の答え。空区間や重複した区間も登録できる。
- 左右で更新方法が違う場合は `for(auto q : mo.ordered_queries())` で回し、`run` の4つの while を個別に書き換えて `ans[q.id]` に保存する。

## ACLとの使い分け

[ACL公式索引](https://atcoder.github.io/ac-library/production/document_ja/index.html) を基準にする。
一般の `dsu/fenwick_tree/segtree/lazy_segtree/modint/maxflow/mincostflow/twosat/convolution` はACLを優先する。
既存のUnionFind/FenwickTree/RMQはAPI互換のため残した。FenwickTreeには下限探索がある。
Kruskalの内部ではACL dsu、二項係数・桁DPではACL modintを利用する。
[Z-algorithm](https://atcoder.github.io/ac-library/production/document_ja/string.html) はACLを直接使う。
[SCC](https://atcoder.github.io/ac-library/production/document_ja/scc.html) もACLで代替できるが、本体には長いグラフでも再帰しない版を残した。

## 検証方法

リポジトリルートで実行する。外部Pythonパッケージは不要、`g++` がPATH上に必要。

```sh
python library/tests/run_tests.py --snippets
python library/tests/run_tests.py --debug-stl
python library/tests/run_tests.py --ubsan
```

`--snippets` は各本体に空のmainを足して個別にコンパイル・実行し、全本体を結合した場合もコンパイルする。
テンプレートの実際の利用は別のC++テストで検証する。
`--ubsan` は使用コンパイラがUndefinedBehaviorSanitizerに対応する場合のみ利用可能。
`--debug-stl` はlibstdc++のイテレータ・コンテナ境界チェックを有効にする。
実行ファイルは一時ディレクトリに作成し、終了時に片付ける。
