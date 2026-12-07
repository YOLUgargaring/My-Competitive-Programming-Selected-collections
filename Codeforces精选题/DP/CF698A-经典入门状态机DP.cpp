/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: AC */
/* Rating of this problem: 1400 | CLIST: NaN */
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

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    vector<vector<int>>dp(n+1,vector<int>(3,MX));//dp[i][0/1/2],第i天休息/比赛/锻炼时,休息的最少天数
    for(int i=1;i<=n;i++) cin>>a[i];//a[i]∈{0,1,2,3},0:无锻炼无比赛,1:无锻炼有比赛,2:有锻炼无比赛,3:有锻炼有比赛
    dp[0][0]=dp[0][1]=dp[0][2]=0;   
    for(int i=1;i<=n;i++){
        int c=a[i];
        dp[i][0]=min({dp[i-1][0],dp[i-1][1],dp[i-1][2]})+1;//休息可连续
        if(c==1||c==3) dp[i][1]=min(dp[i-1][0],dp[i-1][2]);//有比赛可打
        if(c==2||c==3) dp[i][2]=min(dp[i-1][0],dp[i-1][1]);//健身房开放
    }
    int ans=min({dp[n][0],dp[n][1],dp[n][2]});
    cout<<ans<<endl;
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