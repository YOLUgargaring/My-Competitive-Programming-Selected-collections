/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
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
#define MX LLONG_MAX/2
#define MN INT_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

struct KRT{//Kruskal重构树,每次合并时创建一个新节点最为两个连通块根的父节点
    vector<int>fa;//父节点数组,原图中所有点为重构树的叶子节点
    vector<vector<int>>tr;//重构树结构
    vector<int>val;//每次合并所记录的信息
    int tot;

    KRT(int n):fa(2*n+5),tr(2*n+5),val(2*n+5),tot(n){
        for(int i=1;i<=n;i++) fa[i]=i;
    }

    int find(int x){
        if(fa[x]==x) return x;
        else return fa[x]=find(fa[x]);
    }

    void unio(int x,int y,int w,vector<int>&sum,vector<int>&dp){//连通块合并,重构树构建
        int fx=find(x);
        int fy=find(y);
        if(fx==fy) return;
        tot++;
        val[tot]=w;
        fa[tot]=tot;
        fa[fx]=fa[fy]=tot;
        tr[tot].push_back(fx);
        tr[tot].push_back(fy);
        sum[tot]=sum[fx]+sum[fy];
        dp[tot]=max(min(dp[fx],w)-sum[fy],min(dp[fy],w)-sum[fx]);//KRT合并作为状态转移
    }

    bool chk(int x,int y){//判断x和y是否不属于同一个连通块
        return find(x)^find(y);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vector<int>c(n+1);
    vector<array<int,3>>eg(m);
    //将宽度阈值下的连通块合并历史用Kruskal重构合并为一棵二叉树,再在KRT上自底向上树形DP
    //处理到一条边w合并连通块时,此边w为两连通块之间当前最宽也是最后会被卡住的通道宽度 -> 降序KRT
    //对KRT的每个节点u,维护:
    //sum[u]:u的子树中全部糖果增加的宽度之和;
    //dp[u]:进入u所在的连通块且尚未吃该块的糖果时,允许的可以吃完u子树的所有糖果的最大宽度
    //每个房间为叶子,所以DP初始状态: i:1->n,dp[i]=INF,sum[i]=c[i]
    //KRT合并作为状态转移:
    //当前边w合并子树x,y时,创建父节点u -> sum[u]=sum[x]+sum[y]
    //必须吃完一个子树的糖果后,再跨越边w,进入另一个子树吃完糖果
    //假设先吃完子树x,再吃子树y: 吃完子树x的后,宽度增加sum[x] -> 跨边w进入子树y,宽度必须<=w -> 进入子树y后,宽度必须<=dp[y]
    //则先吃x再吃y所进入u的宽度上限为: min(dp[y],w)-sum[x];反之先吃y再吃x -> 进入u的宽度上限为: min(dp[x],w)-sum[y]
    //两种情况去更优的 -> dp[u]=max(min(dp[y],w)-sum[x],min(dp[x],w)-sum[y])
    //合并完成最后图连通,所有点合并到唯一KRT根,根节点root即为krt.find(1) -> 最终答案ans=dp[root],dp[root]<=0说明无法吃完所有糖果
    vector<int>sum(2*n+5);
    vector<int>dp(2*n+5);
    rep1(i,1,n) cin>>c[i];
    for(auto &e:eg) cin>>e[0]>>e[1]>>e[2];
    sort(all(eg),[](const array<int,3>&a,const array<int,3>&b){return a[2]>b[2];});
    rep1(i,1,n){
        dp[i]=MX;
        sum[i]=c[i];
    }
    KRT krt(n);
    for(auto &e:eg) krt.unio(e[0],e[1],e[2],sum,dp);
    int rt=krt.find(1);
    int ans=dp[rt]<=0?-1:dp[rt];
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