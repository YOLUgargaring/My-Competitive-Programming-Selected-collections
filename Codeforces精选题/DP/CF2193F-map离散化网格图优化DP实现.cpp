/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1600 | CLIST: NaN */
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
#define Tcase 1

using namespace std;

/*=============...solving...=============*/
void solve(){
    int n;
    cin>>n;
    int ax,ay,bx,by;
    cin>>ax>>ay>>bx>>by;
    vector<int>x(n),y(n);
    vector<vector<int>>dp(n+5,vector<int>(2));//dp[i][0/1]: 从起点送到第i列(离散化后的)最高点/最低点的最短时间
    map<int,int>high,low;//只取离散化后每列的最高点/最低点
    //low[i]:第i列(离散化后的)最低点, high[i]:第i列(离散化后的)最高点
    //dp[i][0]=min(dp[i-1][0]+d(high[i-1],low[i]),dp[i-1][1]+d(low[i-1],low[i]))+d(high[i]+low[i])
    //dp[i][1]=min(dp[i-1][1]+d(high[i],low[i-1]),dp[i-1][0]+d(high[i],high[i-1]))+d(high[i]+low[i])
    for(int &a:x) cin>>a;
    for(int &a:y) cin>>a;
    high[ax]=low[ax]=ay;
    high[bx]=low[bx]=by;
    for(int i=0;i<n;i++){
        high[x[i]]=max(high[x[i]],y[i]);
        if(!low.count(x[i])) low[x[i]]=y[i];
        else low[x[i]]=min(low[x[i]],y[i]);
    }
    int i=0,last=ax;//离散化下标/前一个列(离散化后的)的x坐标
    for(auto[l,r]:high){
        if(l==ax) continue;
        int dis=l-last+high[l]-low[l];
        i++;
        dp[i][0]=min(dp[i-1][0]+abs(high[last]-low[l]),dp[i-1][1]+abs(low[l]-low[last]))+dis;
        dp[i][1]=min(dp[i-1][1]+abs(low[last]-high[l]),dp[i-1][0]+abs(high[l]-high[last]))+dis;
        last=l;
    }
    cout<<dp[i][0]<<endl;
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