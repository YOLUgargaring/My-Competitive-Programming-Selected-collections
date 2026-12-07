/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
/* Problem ID: CF 607 B | Problem Link: https://codeforces.com/problemset/problem/607/B  */
/* Time:  2026-08-04 20:03:51 */
#pragma GCC optimize("O3,unroll-loops")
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
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define range(member,from) for(const auto&member:from)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(const auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr iterator
#define MX INT_MAX/2
#define LMX LLONG_MAX/2
#define MN INT_MAX/2
#define LMN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    vector<vector<int>>dp(n+1,vector<int>(n+1,MX));//dp[l][r]:消除区间[l,r]花费的最少次数
    //回文子数组能一次性消除,则dp[i][i]=1,dp[i][i+1]=1,a[i]=a[i+1];2,a[i]≠a[i+1]
    //对于区间[l,r]: 若a[l]=a[r],dp[l][r]=dp[l+1][r-1],枚举分割点k,dp[l][r]=min(k:l->r-1){dp[l][k]+dp[k+1][r]}
    rep1(i,1,n) cin>>a[i];
    rep1(i,1,n) dp[i][i]=1;
    rep1(i,1,n-1) dp[i][i+1]=1+(a[i]!=a[i+1]);
    rep1(i,3,n){
        for(int l=1;l+i-1<=n;l++){
            int r=l+i-1;
            if(a[l]==a[r]) dp[l][r]=dp[l+1][r-1];
            rep1(k,l,r-1) dp[l][r]=min(dp[l][r],dp[l][k]+dp[k+1][r]);
        }
    }
    cout<<dp[1][n];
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