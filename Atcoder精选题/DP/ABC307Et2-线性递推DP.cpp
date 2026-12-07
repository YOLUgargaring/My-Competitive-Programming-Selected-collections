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

/*
    dp[i][0/1]:完成了前i人的选择后第i个人与第一个人的数相同/不同的方案数
    num[i]=num[1]->num[i-1]!=num[1] => dp[i][0]=dp[i-1][1]
    num[i]!=num[1]->num[i-1]=num[1],m-1种选法;num[i-1]!=num[1],m-2种选法 => dp[i][1]=dp[i-1][0]·(m-1)+dp[i-1][1]·(m-2)
    dp[1][0]=m,dp[1][1]=0,求dp[n][1],dp[i-1]在dp[i]更新后不会再用到,所以可简化为dp0和dp1
*/

/*=============...solving...=============*/
void solve(){
    int n,m;
    cin>>n>>m;
    int dp0=m;
    int dp1=0;
    for(int i=2;i<=n;i++){
        int tdp0=dp1%mod;
        int tdp1=((dp0*(m-1))%mod+(dp1*(m-2))%mod)%mod;
        dp0=tdp0;
        dp1=tdp1;
    }
    cout<<dp1%mod;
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