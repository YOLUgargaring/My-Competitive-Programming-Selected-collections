/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: 1038 */
/* Problem ID: AT ABC468 E | Problem Link: https://atcoder.jp/contests/abc468/tasks/abc468_e  */
/* Time:  2026-08-11 11:45:41 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
#define usi unsigned int
#define db long double
#define endl '\n'
#define pii pair<int,int>
#define tri tuple<int,int,int>
#define fr first
#define sc second
#define prque priority_queue 
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep0(i,l,r) for(int i=l;i<r;i++)
#define rep1(i,l,r) for(int i=l;i<=r;i++)
#define rep(i,l,r,d) for(int i=l;i<=r;i+=d)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecgrid(type,name,n,m) vector<vector<type>>name(n,vector<type>(m))
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define quit(content) cout<<content<<endl;return;
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

const int N=5e5+10;
int t[N];

int qpow(int a,int b){
    int res=1;
    while(b>0){
        if(b%2==1) res=(res*a)%mod;
        a=(a*a)%mod;
        b/=2;
    }
    return res;
}

int inv(int x){
    return qpow(x,mod-2);
}

void init(){
    t[1]=1;
    rep1(i,2,N-1) t[i]=(t[i-1]+inv(i)%mod)%mod;
}

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    init();
    //设f(l,r)=∑(i:l->r){a[i]}/(r-l+1),需求出∑(l,r:1≤l≤r≤n){f(l,r)}
    //设T[i]=∑(k:1->i){1/k},pre[i]=∑(k:1->i){a[i]} -> f(l,r)=(pre[r]-pre[l-1])/(r-l+1)
    //∑(l,r:1≤l≤r≤n){f(l,r)}=∑(l,r:1≤l≤r≤n){(pre[r]-pre[l-1])/(r-l+1)}
    //pre[r]之和r有关,pre[l-1]之和l有关,r-l+1即区间长度,将上述式子拆开分为pre[r]和pre[l-1]的,即枚举r和l,再求和不同区间长度的累和
    //∴ ∑(l,r:1≤l≤r≤n){(pre[r]-pre[l-1])/(r-l+1)}=∑(r:1->n){∑(l:1->r){pre[r]/(r-l+1)}}-∑(l:1->n){∑(r:l->n){pre[l-1]/(r-l+1)}}
    //对于∑(l:1->r){pre[r]/(r-l+1)},r固定,l从1枚举到r,1/(r-l+1)的值对应1/r,1(r-1),...,1/1,所以1/(r-l+1)累和即为T[r]
    //对于∑(r:l->n){pre[l-1]/(r-l+1)},l固定,r从l枚举到n,1/(r-l+1)的值对应1/1,1/2,...,1/(n-l+1,所以1/(r-l+1)累和即为T[n-l+1]
    //∴ ∑(r:1->n){∑(l:1->r){pre[r]/(r-l+1)}}-∑(l:1->n){∑(r:l->n){pre[l-1]/(r-l+1)}}
    //  =∑(r:1->n){T[r]×pre[r]}-∑(l:1->n){T[n-l+1]×[pre[l-1]]}
    //r,l都是从1枚举到n,所以上述式子可进一步化简为 ∑(i:0->n){(T[i]-T[n-i])×pre[i]}
    vector<int>a(n+1);
    vector<int>pre(n+1);
    rep1(i,1,n){
        cin>>a[i];
        pre[i]=(pre[i-1]+a[i])%mod;
    }
    int ans=0;
    rep1(i,0,n) ans=(ans+(t[i]-t[n-i])*pre[i])%mod;
    cout<<ans%mod;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(TCASE) cin>>T;
    // init();
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/