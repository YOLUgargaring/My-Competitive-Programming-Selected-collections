/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu CF797E | Problem Link: https://www.luogu.com.cn/problem/CF797E  */
/* Frist Meet Time:  2026-11-16 15:38:06 */
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
// #define int long long int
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
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define TCASE 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    // 对于步长较大的k,可以暴力枚举跳出界在短时间得出答案
    // 对于步长较小的k,单次重复模拟跳出界会用很多次,但k较小,可以考虑DP预处理在查询时直接得出答案
    // 设dp[i][k]为从下标i开始,以k为步长往后跳出界所需的次数,则从i出发的下一个位置nxt=i+a[i]+k
    // 若nxt>n,dp[i][k]=1;nxt≤n,dp[i][k]=dp[nxt][k]+1
    // 可倒序枚举n计算dp[i][k]
    int n,q;
    cin>>n;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    int lim=sqrt(n);
    vecgrid(int,dp,n+1,lim+1);
    irep(i,n,1){
        rep1(k,1,lim){
            int nxt=i+a[i]+k;
            if(nxt>n) dp[i][k]=1;
            else dp[i][k]=dp[nxt][k]+1;
        }
    }
    cin>>q;
    while(q--){
        int p,k;
        cin>>p>>k;
        if(k<=lim) cout<<dp[p][k]<<endl;
        else{
            int res=0;
            while(p<=n){
                p=p+a[p]+k;
                res++;
            }
            cout<<res<<endl;
        }
    }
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