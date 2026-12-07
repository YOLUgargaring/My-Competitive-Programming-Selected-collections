/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
/* Problem ID: CF 19 B | Problem Link: https://codeforces.com/problemset/problem/19/B  */
/* Time:  2026-08-03 19:45:36 */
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
#define range(type,name) for(const auto&type:name)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(const auto&x:name) cout<<x<<" ";
#define coutfix(x) fixed<<setprecision(x)
#define st_it set<int>::iterator
#define mst_it multiset<int>::iterator
#define list_it list<int>::iterator
#define itr ::iterator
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

struct node{
	int s;//体积
	int v;//价值
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
	cin>>n;
    int V=0;
	vector<node>a(n+1);
    //第i件物品需要时间t[i]扫描,可以偷走t[i]件物品,即支付第i件物品的钱可以获得t[i]+1件物品
    //求获得所有n件物品支付最少的钱,转化为01背包问题 -> 对于第i个物品,体积为t[i]+1,价值为c[i],背包容量V为max{t[i]+1}+n
    //需要支付最少的钱,即求放进背包物品的价值和最小,转移公式中的max改为min即可
    //最终在所有满足条件的物品个数的方案中取最小值
	for(int i=1;i<=n;i++){
        cin>>a[i].s>>a[i].v;
        a[i].s++;
        V=max(V,a[i].s);
    }
    V+=n;
    vector<int>dp(V+1,LMX);
    dp[0]=0;
	for(int i=1;i<=n;i++){
		for(int j=V;j>=a[i].s;j--) dp[j]=min(dp[j],dp[j-a[i].s]+a[i].v);
	}
    int ans=LMX;
    rep1(i,n,V) ans=min(ans,dp[i]);
    cout<<ans;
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