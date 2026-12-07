/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: CF 2143 D1 | Problem Link: https://codeforces.com/contest/2143/problem/D1  */
/* Frist Meet Time:  2026-08-22 19:16:34 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define quit(content) {cout<<content<<endl;return;}
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MIN/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define TCASE 1

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    //一个序列为好序列需满足每个元素染色黑白两色c∈{0,1}后不存在这着(i,j)时i<j,a[i]>a[j]且c[i]=c[j]
    //若存在i<j<k的(i,j,k),a[i]>a[j]>a[k],则存在一个三元环,无法相邻两点染色不同
    //所以合法序列需满足不存在最长下降子序列的长度大于2的子序列,由Dilworth定理,合法序列可划分为不超过2个单调不下降子序列
    //设dp[i][j][k]:考虑前i个数,划分的第1个/第2个单调不降子序列的最大值分别为j,k的合法序列数,dp[0][0][0]=1
    //对于第i个数a[i],若不加入a[i],dp[i][j][k]可以加上dp[i-1][j][k]的答案
    //若a[i]≥j,则a[i]可以加入到第一个单调不降子序列末尾,dp[i][a[i]][k]可加上dp[i-1][j][k]的答案
    //若j≥a[i]≥k,则a[i]可以加入到第二个单调不降子序列末尾,dp[i][j][a[i]]可加上dp[i-1][j][k]的答案
    //若a[i]<k,则a[i]无法加入到这两个单调不降子序列中的任何一个,对答案没有贡献
    vector dp(n+1,vector<vector<int>>(n+1,vector<int>(n+1)));
    dp[0][0][0]=1;
    rep1(i,1,n){
        rep1(j,0,n){
            rep1(k,0,n){
                dp[i][j][k]=(dp[i][j][k]+dp[i-1][j][k])%mod;
                if(a[i]>=j) dp[i][a[i]][k]=(dp[i][a[i]][k]+dp[i-1][j][k])%mod;
                else if(a[i]>=k) dp[i][j][a[i]]=(dp[i][j][a[i]]+dp[i-1][j][k])%mod;
            }
        }
    }
    int ans=0;
    rep1(j,0,n){
        rep1(k,0,n) ans=(ans+dp[n][j][k])%mod;
    }
    cout<<ans<<endl;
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