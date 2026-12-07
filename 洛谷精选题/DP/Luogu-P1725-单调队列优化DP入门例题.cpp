/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: luogu绿 | CLIST: NaN */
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

/*=============...solving...=============*/
void solve(){
    int n,L,R;
    cin>>n>>L>>R;
	vector<int>dp(n+1,MN);//dp[i]:跳到位置i时的最大值
    //dp[i]=max(i-j∈[L,R]){dp[j]+a[i]},普通DP枚举 -> TLE
    //对于每个i,真正变化的是dp[j] -> 维护滑动窗口中dp[j]的最值
    //转移方程改写为: dp[i]=a[i]+max(j:i-R->i-L){dp[j]}, 对于每个i,其最值查询区间为[i-R,i-L]
	vector<int>a(n+1);
	for(int i=0;i<=n;i++) cin>>a[i];
    deque<pii>Qmx;//{dp[pos],pos}
    dp[0]=a[0];
    int ans=MN;
	for(int i=1;i<=n;i++){
        int p=i-L;
		if(p>=0){
            if(dp[p]>MN){
                while(!Qmx.empty()&&Qmx.back().first<=dp[p]) Qmx.pop_back();
		        Qmx.push_back({dp[p],p});
            }
        }
		while(!Qmx.empty()&&Qmx.front().second<i-R) Qmx.pop_front();
		if(!Qmx.empty()) dp[i]=Qmx.front().first+a[i];
        if(i+R>n) ans=max(ans,dp[i]);
	}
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