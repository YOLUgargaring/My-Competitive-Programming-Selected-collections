/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: luogu蓝 | CLIST: NaN */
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
#define unmap unordered_map
#define unset unordered_set
#define all(x) x.begin(),x.end()
#define rep(x,n,t) for(int i=x;i<n;i+=t)
#define coutfix(x) fixed<<setprecision(x)
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

constexpr int N=11;
constexpr int NK=85;
constexpr int LIM=(1<<9)+10;

int dp[N][NK][LIM];//dp[i][k][lim]:ixi的棋盘放k个国王状态总数为lim的方案数

/*=============...solving...=============*/
void solve(){
    int n,K;
    cin>>n>>K;
    dp[0][0][0]=1;
    int lim=1<<n;//每一行状态总数
    for(int i=0;i<n;i++){
        for(int j=0;j<=K;j++){
            for(int k=0;k<lim;k++){
                if(!dp[i][j][k]) continue;
                for(int nk=0;nk<lim;nk++){//枚举下一行国王的状态
                    if(nk&(nk<<1)) continue;//此行国王直接不能相邻
                    // o o w w o o ->X ,nk<<1即nk左边那格
                    if(nk&((k<<1)|k|(k>>1))) continue;//也不能和上一行的国王相邻
                    /* o o w o w o  k:上面那行那格,k<<1:k左边那格,k>>1:k右边那格
                       o o o w o o ->X */
                    int cnt=__builtin_popcount(nk);//当前行的国王数
                    if(j+cnt>K) continue;
                    dp[i+1][j+cnt][nk]+=dp[i][j][k];//合法则加上方案数
                }
            }
        }
    }
    int ans=accumulate(dp[n][K],dp[n][K]+lim,0LL);//累加所有状态的方案
    cout<<ans;
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve();
    return 0;
}
/*Coding by YOLU_gargaring*/