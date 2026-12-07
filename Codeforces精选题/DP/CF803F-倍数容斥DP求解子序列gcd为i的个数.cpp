/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2000 | CLIST: NaN */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
#define int long long int
#define i32 int32_t
#define i64 int64_t
#define i128 __int128
#define ust unsigned short int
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
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(type,name) for(auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
// #define mod (int)(998244353)
#define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vecin(int,a,n);
    //子序列GCD=1的个数即为子序列个数2^n-1减去所有GCD>1的子序列个数
    //思路类似LC#3312,倍数容斥DP求解 -> 倒叙枚举i,记录i的倍数总数为c,记dp[i]=2^c-1,dp[i]也为子序列GCD=i的个数
    //为了避免重复记录dp[i],在枚举每个i中枚举i的倍数j,dp[i]-=dp[j]减去重复结果
    int mx=ranges::max(a);
    vector<int>pow2(n+1);
    vector<int>cnt(mx+1);
    vector<int>dp(mx+1);
    for(int x:a) cnt[x]++;
    pow2[0]=1;
    for(int i=1;i<=n;i++) pow2[i]=(pow2[i-1]*2LL)%mod;//预处理2^x
    for(int i=mx;i>=1;i--){
        int c=0;
        for(int j=i;j<=mx;j+=i) c=(c+cnt[j])%mod;
        dp[i]=pow2[c]-1;
        for(int j=2*i;j<=mx;j+=i) dp[i]=(dp[i]-dp[j]+mod)%mod;//减去重复结果,+mod再%mod防止出现负数
    }
    cout<<dp[1];
} 
/*=============...solving...=============*/

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    int T=1;
    if(Tcase) cin>>T;
	while(T--) solve_by_YOLU();
    return 0;
}
/*Coding by YOLU_gargaring*/