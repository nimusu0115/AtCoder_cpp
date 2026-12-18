#include<bits/stdc++.h>
using namespace std;
using ll = long long;
// a,bはLLONG_MIN以外。中間係数と特殊解がlong longに収まる範囲で使う。

// 拡張ユークリッドの互除法。
// ax + by = gcd(a,b) を満たす係数を x,y に格納し、gcd(a,b) を返す。
ll extGCD(ll a,ll b,ll &x,ll &y){
    assert(a != LLONG_MIN && b != LLONG_MIN);
    if (b == 0) {
        x = a < 0 ? -1 : 1;
        y = 0;
        return a < 0 ? -a : a;
    }

    ll x1,y1;
    ll g = extGCD(b,a % b,x1,y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

// 一次不定方程式 ax + by = c の特殊解を x,y に、gcd(|a|,|b|)を g に格納する。
// 解が存在すれば true、存在しなければ false を返す。
bool solveDiophantine(ll a,ll b,ll c,ll &x,ll &y,ll &g){
    if (a == 0 && b == 0) {
        x = y = g = 0;
        return c == 0;
    }
    g = extGCD(a,b,x,y);
    if(c % g != 0) return false;

    ll scale = c / g;
    x *= scale;
    y *= scale;
    return true;
}
