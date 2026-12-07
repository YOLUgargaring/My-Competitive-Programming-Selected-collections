/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P2764 | Problem Link: https://www.luogu.com.cn/problem/P2764  */
/* Time:  2026-07-30 13:18:41 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define MX LLONG_MAX/2
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

class Hungary{//匈牙利算法二分图匹配
private:
    int L;//左边点个数
    int R;//右边点个数
    vector<vector<int>>tu;//邻接表图
    vector<int>Lmatch;//左边点所匹配的右边点
    vector<int>Rmatch;//右边点所匹配的左边点
    vector<bool>vis;
    int matchCount;//匹配边数
    vector<array<int,2>>matchResult;//匹配结果

public:
    Hungary(int n,int m):L(n),R(m),matchCount(0){
        tu.assign(n+1,{});
        Lmatch.assign(n+1,0);
        Rmatch.assign(m+1,0);
        vis.assign(m+1,false);
    }

    void addEdge(int u,int v){//加入边
        tu[u].push_back(v);
    }

    bool dfs(int u){//DFS匹配
        for(const auto &v:tu[u]){
            if(vis[v]) continue;
            vis[v]=true;
            if(!Rmatch[v]||dfs(Rmatch[v])){
                Rmatch[v]=u;
                Lmatch[u]=v;
                return true;
            }
        }
        return false;
    }

    void Macth(){//二分图最大匹配,查询前需调用此接口
        for(int i=1;i<=L;i++){
            fill(vis.begin(),vis.end(),false);
            if(dfs(i)) matchCount++;
        }
        for(int i=1;i<=L;i++){
            if(Lmatch[i]) matchResult.push_back({i,Lmatch[i]});
        }
    }

    int queryMaxMatch(){//查询二分图最大匹配的边数
        return matchCount;
    }

    vector<array<int,2>> queryMatchInfo(){//查询具体匹配的边
        return matchResult;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    //将图分为出点和入点放入二分图
    //左边点:能有一个后继的点,即该点i在原图中存在i->y
    //右边点:能有一个前驱的点,即该点i在原图中存在x->i
    //一个点i可能同时拥有前驱和后继即x->i->y,所以二分图初始左右点集都为原图点集V
    //DAG中每条路径中的点i最多只能有一个前驱,最多只能有一个后继 -> 二分图匹配保证左边的i最多被匹配一次,右边的i也最多被匹配一次
    //设原图点数为N,二分图最大匹配为M,假设最少路径覆盖数为k,则所有路径中的边数之和为N-k
    //路径中每个点最多一个前驱,最多一个后继,这些路径中的边在二分图中恰好构成一个大小为N-k的匹配 -> M≥N-k ->k≥N-M
    //换个角度,二分图最大匹配选出M条边作为路径的边,每个点出度入度不超过1,无环,构成的路径不会相交 -> k≤N-M
    //N-M≤k≤N-M -> 所以最少路径覆盖数为k=N-M;对于路径,匹配的边即为原图中最小路径覆盖的边
    Hungary hun(n,n);
    while(m--){
        int u,v;
        cin>>u>>v;
        hun.addEdge(u,v);
    }
    hun.Macth();
    vector<int>pre(n+1);//每个节点前驱,用于恢复路径 
    vector<int>nxt(n+1);//每个节点前后继,用于恢复路径 
    int M=hun.queryMaxMatch();
    auto match=hun.queryMatchInfo();
    for(const auto&[u,v]:match){
        nxt[u]=v;
        pre[v]=u;
    }
    rep1(i,1,n){
        if(pre[i]) continue;//没有前驱的作为一条路径的起点开始输出路径
        int u=i;
        while(u){//输出到没有后继,一条路径结束
            cout<<u<<" ";
            u=nxt[u];
        }
        cout<<endl;
    }
    cout<<n-M;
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