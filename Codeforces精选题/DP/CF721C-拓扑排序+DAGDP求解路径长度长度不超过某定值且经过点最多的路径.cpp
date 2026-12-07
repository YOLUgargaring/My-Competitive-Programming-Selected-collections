/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 1800 | CLIST: NaN */
/* Problem ID: CF 721 C | Problem Link: https://codeforces.com/problemset/problem/721/C  */
/* Time:  2026-08-04 19:03:47 */
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2")
#include<bits/stdc++.h>
// #define int long long int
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
    int n,m,t;
    cin>>n>>m>>t;
    vector<vector<pii>>tu(n+1);
    vector<int>in(n+1);
    rep1(i,1,m){
        int u,v,w;
        cin>>u>>v>>w;
        tu[u].push_back({v,w});
        in[v]++;
    }
    vector<vector<int>>dp(n+1,vector<int>(n+1,MX));//dp[v][k]:起点1到点v经过k个点的最短路径长度
    vector<vector<int>>pre(n+1,vector<int>(n+1,-1));//pre[v][k]:起点1到点v经过k个点的最短路径长度的前驱点
    dp[1][1]=0;
    queue<int>q;
    vector<int>vec;//点的拓扑序
    rep1(i,1,n){
        if(in[i]==0) q.push(i);
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        vec.push_back(u);
        for(auto &[v,w]:tu[u]){
            in[v]--;
            if(in[v]==0) q.push(v);
        }
    }
    range(u,vec){
        for(auto &[v,w]:tu[u]){
            rep1(i,2,n){//枚举路径边个数
                if(dp[u][i-1]+w<dp[v][i]){//dp转移
                    dp[v][i]=dp[u][i-1]+w;
                    pre[v][i]=u;
                }
            }
        }
    }
    int ans=n;
    vector<int>path;
    irep(i,n,1){
        if(dp[n][i]<=t){
            ans=i;
            break;
        }
    }
    int pos=n,dep=ans;
    while(pos!=-1){//恢复路径
        path.push_back(pos);
        pos=pre[pos][dep];
        dep--;
    }
    ranges::reverse(path);
    cout<<ans<<endl;
    vecoutlist(path);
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