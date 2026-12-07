/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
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
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>to(n+1);
    vector<int>vis(n+1);//访问标记,用不同数字染色
    vector<int>tim(n+1);//每次dfs到达的时间
    vector<int>dp(n+1);//每个点的能到达点的数量
    //基环森林中,环上点能到达的数量为环的大小
    int ans=0;
    int f=-1;
    for(int i=1;i<=n;i++) cin>>to[i];
    auto dfs=[&](auto&self,int u,int c,int t){
        if(vis[u]){
            if(vis[u]==c){//回到了自身,发现环且u在环上
                dp[u]=t-tim[u];//环的大小
                return u;
            }
            return f;
        }
        vis[u]=c;
        tim[u]=t;
        int e=self(self,to[u],c,t+1);
        if(e==-1) dp[u]=dp[to[u]]+1;//前一个点不在环上
        else if(e==u) return f;
        else dp[u]=dp[to[u]];//两点都在环上
        return e;
    };
    for(int i=1;i<=n;i++) dfs(dfs,i,i,1);//每个点计算贡献
    for(int i=1;i<=n;i++) ans+=dp[i];
    cout<<ans<<endl;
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