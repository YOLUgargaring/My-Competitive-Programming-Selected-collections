/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1900 | CLIST: NaN */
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
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>r(n+1);
    vector<int>in(n+1);
    vector<int>dp(n+1);
    //所有点入读任意且出度固定为1 -> 基环森林
    //G1: 最长链长度+2; G2: 每颗基环树的子树大小的最大值+2; +2:初始状态需+1,连续两年状态相同需+1
    //G1: dp[v]=max(dp[v],dp[u]+1); G2: son[v]+=son[u],ans=max(ans,son[v])
    for(int i=1;i<=n;i++){
        cin>>r[i];
        in[r[i]]++;
    }
    queue<int>q;
    for(int i=1;i<=n;i++){
        if(in[i]==0) q.push(i); 
    }
    int ans=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        int v=r[u];
        dp[u]++;
        ans=max(ans,dp[u]);
        dp[v]+=dp[u];
        in[v]--;
        if(in[v]==0) q.push(v);
    }
    cout<<ans+2<<endl;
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