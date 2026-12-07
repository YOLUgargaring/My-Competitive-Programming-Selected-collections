/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
// #define db long double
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
const int N=2e5+10;

int fac[N];
int invfc[N];//与计算阶乘和逆元求解组合数

int qpow(int a,int b){
    int res=1;
    while(b>0){
        if(b%2==1) res=(res*a)%mod;
        a=(a*a)%mod;
        b/=2;
    }
    return res;
}

int Cnr(int n,int r){
    if(r<0||r>n) return 0;
    return fac[n]*invfc[r]%mod*invfc[n-r]%mod;
}

void pre(int n){
    fac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=(fac[i-1]*i)%mod;
    invfc[n]=qpow(fac[n],mod-2);
    for(int i=n-1;i>=0;i--) invfc[i]=(invfc[i+1]*(i+1))%mod;
}//预计算阶乘和逆元

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    pre(n);
    vector<int>L(n),R(n);
    for(int i=0;i<n;i++) cin>>L[i]>>R[i];
    vector<int>da(n+2,0);//只能去a的球员数
    vector<int>db(n+2,0);//只能去b的球员数
    vector<int>dab(n+2,0);//都可以去的球员数
    for(int i=0;i<n;i++){
        int al=L[i];
        int ar=R[i];
        if(al<=ar){//k∈[Li,Ri],只能去a
            da[max(0LL,al)]++;
            da[min(n,ar)+1]--;
        }
        int bl=n-R[i];
        int br=n-L[i];
        if(bl<=br){//k∈[n-Li,R-Li],只能去b
            db[max(0LL,bl)]++;
            db[min(n,br)+1]--;
        }
        int il=max(al,bl);
        int ir=min(ar,br);
        if(il<=ir){//同时满足能去a和去b的交集区间
            dab[max(0LL,il)]++;
            dab[min(n,ir)+1]--;
        }
    }
    int ans=0;
    int ca=0,cb=0,cab=0;
    for(int i=0;i<=n;i++){//扫描每个i
        ca+=da[i];
        cb+=db[i];
        cab+=dab[i];
        if(ca+cb-cab==n){
            int msa=n-cb;//只能去a的
            int flx=cab;//都可以去的
            //从都能去的中选必须去a的
            if(i>=msa&&i<=msa+flx) ans=(ans+Cnr(flx,i-msa))%mod;//方案数为C(flx,i-msa)
        }
    }
    cout<<ans%mod;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T;
    //cin>>T;
	  T=1;
	  while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/