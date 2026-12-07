/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2100 | CLIST: NaN */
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

struct event{
    int a,b,t;
};

/*=============...solving...=============*/
void solve(){
    int n,m,d;
    cin>>n>>m>>d;
    vector<event>ev(m+1);
    vector<vector<int>>dp(2,vector<int>(n+1));
    /*
        dp[i][j]:放第i个烟花时在位置j时的最大值
        dp[i][j]=max(k∈[j-d×Δt,j+d×Δt]){dp[i][j],dp[i-1][k]+b[i]-|a[i]-j|} -> O(m×n^2) -> must f**king TLE
        b[i]为常量可提出去,且i,j固定时,|a[i]-j|也固定,化简转移方程:dp[i][j]=max(k∈valid){dp[i-1][k]}+b[i]-|a[i]-j|
        关键:max(k属于[j-d×Δt,j+d×Δt]){dp[i-1][k]},对于每个j,查询区间[L,R]固定 -> 滑动窗口优化
        dp[i][k]只依赖于dp[i-1][k] -> 滚动数组降维
    */
    for(int i=1;i<=m;i++) cin>>ev[i].a>>ev[i].b>>ev[i].t;
    for(int i=1;i<=n;i++) dp[0][i]=0;
    for(int i=1;i<=m;i++){
        int now=i&1;
        int pre=now^1;//轮换
        int lim=d*(ev[i].t-ev[i-1].t);
        deque<pii>dq;
        int p=1;
        for(int j=1;j<=n;j++){
            while(p<=min(n,j+lim)){
                while(!dq.empty()&&dq.back().first<=dp[pre][p]) dq.pop_back();
                dq.push_back({dp[pre][p],p});
                p++;
            }
            while(!dq.empty()&&dq.front().second<j-lim) dq.pop_front();
            dp[now][j]=dq.front().first+ev[i].b-abs(ev[i].a-j);//max{dp[i-1][k]}为当前窗口的最大值
        }
    }
    int ans=MN;
    for(int i=1;i<=n;i++) ans=max(ans,dp[m&1][i]);
    cout<<ans<<endl;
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