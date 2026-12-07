/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1200 | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define td third
#define prque priority_queue 
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
 
using namespace std;

const int mod=998244353;

int qpow(int a,int b, int p){
    int res=1;
    int base=a;
    while(b){
        if(b&1){
            res*=base;
            res%=p;
        }
        base*=base;
        base%=p;
        b>>=1;
    }    
    return res;
}

/*
    Ei:i和i+1数字相同,设T为约束集合{E1,E2...En}的子集,N(T)为至少满足T中所有约束的方案数
    则ans = ∑{(k:0->n) (-1)^k∑(|T|=k){N(T)}} = ∑{(k:0->n-1) (-1)^k·C(n,k)·m^(n-k)}+(-1)^n·C(n,n)·m^1
    t1:(a+b)^n=∑{(k:0->n) C(n,k)·a^(n-k)·b^k} => ∑{(k:0->n-1) (-1)^k·C(n,k)·m^(n-k)}=∑{(k:0->n) (-1)^k·C(n,k)·m^(n-k)}-(-1)^n·C(n,n)·m^0
    t1 => ∑{(k:0->n) (-1)^k·C(n,k)·m^(n-k)}=(m-1)^n => ans=(m-1)^n-(-1)^n·C(n,n)·m^0+(-1)^n·C(n,n)·m^1=[ (m-1)^n+(-1)^n·(m-1) ]
    what a 组合数学
*/

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    int t=m-1;
    int ans=qpow(t,n,mod)%mod;
    n%2==0?ans=(ans+t)%mod:ans=(ans-t+mod)%mod;//小心负数取模
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    //cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/