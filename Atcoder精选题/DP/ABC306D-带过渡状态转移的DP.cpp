/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: NaN | CLIST: NaN */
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

const int N=300010;

int dp[N][2];//dp[i][0/1]:吃到第i道菜时无毒/中毒的最大吃美了值
//不考虑吃死状态转移:dp[i+1][0/1]=max(dp[i+1][0/1],dp[i][0/1]),过渡状态
//考虑会吃死状态转移:dp[i+1][0/1]=max(dp[i][0/1],dp[i][1/0]+Y[i])

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    vector<int>x(n),y(n);
    for(int i=0;i<n;i++) cin>>x[i]>>y[i];
    for(int i=0;i<=n;i++) dp[i][0]=dp[i][1]=MN;
    dp[0][0]=0;
    for(int i=0;i<n;i++){
        x[i]?dp[i+1][1]=max(dp[i][1],dp[i][0]+y[i]):dp[i+1][0]=max(dp[i][0],max(dp[i][1],dp[i][0])+y[i]);
        //中毒只能选无毒 ∴取dp[i][0]+y[i], 无毒能随便选 ∴取max(dp[i][1],dp[i][0])+y[i]
        dp[i+1][1]=max(dp[i+1][1],dp[i][1]);
        dp[i+1][0]=max(dp[i+1][0],dp[i][0]);
    }
    cout<<max(dp[n][0],dp[n][1]);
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