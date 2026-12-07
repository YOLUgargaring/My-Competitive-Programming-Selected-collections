// #pragma GCC optimize("O3")
//KTN code
#include<bits/stdc++.h>
#define int long long int
#define pii pair<int,int>
#define pque priority_queue 
#define umap unordered_map
#define uset unordered_set
#define endl '\n'
#define all(x) x.begin(),x.end()
#define rep(i,s,e) for(int i=s;i<=e;i++)
#define irep(i,l,r) for(int i=l;i>=r;i--)
#define vecin(type,name,n) vector<type>name(n);for(auto&x:name) cin>>x
#define vecgrid(type,name,row,col,val) vector<vector<type>>name(row,vector<type>(col,val))
#define vecube(type,name,row,col,height,val) vector<vector<vector<type>>>name \
                                            (row,vector<vector<type>>(col,vector<type>(height,val)))
#define vecoutline(name) for(const auto&x:name) cout<<x<<endl;
#define vecoutlist(name) for(int i=0;i<name.size();i++) cout<<name[i]<<" \n"[i==name.size()-1];
#define coutfix(x) fixed<<setprecision(x)
#define fastIO ios::sync_with_stdio(0);cin.tie(nullptr);
using namespace std;

constexpr int MX=INT_MAX;
constexpr int MN=INT_MIN;
constexpr long long LMX=LLONG_MAX;
constexpr long long LMN=LLONG_MIN;
constexpr double eps=1e-6;
constexpr long long BIG=1e18;
constexpr int mod=998244353;
// constexpr int mod=1e9+7;
constexpr bool Tcase=0;
/*-------------------------DEFINE WORK END HERE-------------------------*/

struct SCC_VBCC{//Tarjan算法求割点/点双连通分量/构建园方树
    int n,m;//点数/边数
    int tim;//DFS计时器
    vector<vector<pair<int,int>>>tu;//原无向图tu[u]:{v,id}
    vector<int>dfn;//dfn[u]:节点u第一次被DFS访问的时间戳
    vector<int>low;//low[u]:节点u能回溯到的最早栈中节点的时间戳
    int cutcnt;//割点数
    vector<bool>cut;//cut[u]:标记点u是否为割点
    vector<pair<int,int>>stk;//边栈
    int vbcnt;//点双连通分量数
    vector<vector<int>>vbccnd;//点双连通分量列表
    vector<int>vis;//分量编号去重,避免同一点反复加入同一点双连通分量
    vector<vector<int>>rst;//园方树

    SCC_VBCC(int n):n(n),m(0),tim(0),vbcnt(0),cutcnt(0),
                    tu(n+1),dfn(n+1),low(n+1),cut(n+1),vis(n+1){}

    void add(int u,int v){//向图中添加一边u-v
        if(u==v) return;
        m++;
        tu[u].push_back({v,m});
        tu[v].push_back({u,m});
    }

    void Tarjan(int u,int fa){//核心Tarjan算法递归求解割点与边双连通分量,fa为父边编号
        dfn[u]=low[u]=++tim;
        int son=0;//子树数量
        for(auto [v,id]:tu[u]){
            if(!dfn[v]){
                son++;
                stk.push_back({u,v});
                Tarjan(v,id);
                low[u]=min(low[u],low[v]);
                if(low[v]>=dfn[u]){//一个点双连通分量已闭合
                    if(fa!=-1) cut[u]=1;
                    vbcnt++;
                    vbccnd.push_back({});
                    while(1){//持续弹出边栈栈顶边直到树边u-v,这些边构成一个完整的VBCC
                        auto [x,y]=stk.back();
                        stk.pop_back();
                        if(vis[x]!=vbcnt){
                            vis[x]=vbcnt;
                            vbccnd.back().push_back(x);
                        }
                        if(vis[y]!=vbcnt){
                            vis[y]=vbcnt;
                            vbccnd.back().push_back(y);
                        }
                        if(x==u&&y==v) break;
                    }
                }
            }
            else if(id!=fa&&dfn[v]<dfn[u]){//只把指向祖先的回边压栈
                stk.push_back({u,v});
                low[u]=min(low[u],dfn[v]);
            }
        }
        if(fa==-1&&son>=2) cut[u]=1;
    }

    void build(){//求无向图中的割点与点双连通分量
        for(int i=1;i<=n;i++){
            if(!dfn[i]){
                Tarjan(i,-1);
                if(tu[i].empty()){//孤立的单个点也为一个点双连通分量
                    vbcnt++;
                    vbccnd.push_back({i});
                }
            }
        }
    }

    bool isCut(int u){//查询节点u是否为割点,需先调用build()
        return cut[u];
    }

    vector<int> getCuts(){//按节点编号从小到大返回所有割点,需先调用build()
        vector<int>res;
        for(int i=1;i<=n;i++){
            if(cut[i]){
                cutcnt++;
                res.push_back(i);
            }
        }
        return res;
    }

    vector<vector<int>> getAllVBCC(){//返回所有点双连通分量,需先调用build()
        return vbccnd;
    }

    void buildRST(){//构建原图的园方树,需先调用build()
        rst.assign(n+vbcnt+1,{});
        int i=1;
        for(auto&bcc:vbccnd){
            for(int u:bcc){
                rst[n+i].push_back(u);
                rst[u].push_back(n+i);
            }
            i++;
        }
    }
};

void ktn(){
    int n,m;
    cin>>n>>m;
    // 求出图中满足存在一条从s出发经过c最终到达f的简单路径的三元组{s,c,f}的数量
    // 若s,f属于同一个大小大于2的点双,则此点双中除了s,f的任意一点都可以作为合法的路径中转点c
    // 若s,f不属于同一个点双,则则它们之间的简单路径必然经过2个及以上的点双
    // 对原图建圆方树,则问题求对于圆方树的每对圆点s,f,计算它们的路径所经过的方点所代表的点双大小并去除重复计数和路径端点
    // 圆方树的计数权值可设置为圆点权值为-1,方点权值为所在点双大小
    // 方点之间的圆点割点会被重复计算,且起点s和终点f也会被计算,所以圆点权值设为-1可以避免重复计数和路径端点
    // 设w[u]= -1,u为圆点 / |B[i]|,u为点双B[i]对应的方点
    // 所以对于一对原图中的s,f,其答案贡献为∑(u∈path(s,f)){w[u]}
    // 枚举{s,f}点对复杂度为O(N^2),必然TLE -> 不能枚举端点对组合,考虑枚举园方树上每个节点,计算有多少条圆点点对之间的路径经过
    // 设paths[u]为经过u的路径数量,每个节点对答案的贡献为w[u]×paths[u] -> 问题重点转向求paths[u]
    // 考虑树形DP,设cnt[u]为以u为根的子树中的圆点数量,sum为当前子树圆方树中已处理的圆点总数,tot为圆点总数
    // 对于一个点u,若其为圆点,sum初始化为0否则初始化为1,遍历其子节点v,则sum为已处理过的圆点数,cnt[v]为可从子树选的圆点数
    // 则路径数贡献为sum×cnt[v],答案累加w[u]×sum×cnt[v],随后sum+=cnt[v]增加处理的圆点数
    // 处理完子节点后需考虑子树与父节点之间的路径,即路径数贡献额外增加sum×(tot-sum),随后cnt[u]=sum标记u的子树的圆点数
    SCC_VBCC G(n);
    rep(i,1,m){
        int u,v;
        cin>>u>>v;
        G.add(u,v);
    }
    G.build();
    G.buildRST();
    vector<vector<int>>T=G.rst;
    int tot=n+G.vbcnt;
    vector<int>w(tot+1,-1);
    vector<int>cnt(tot+1);
    vector<bool>vis(tot+1);
    rep(i,n+1,tot) w[i]=G.vbccnd[i-n-1].size();
    int ans=0;
    auto dfs=[&](auto&&dfs,int u,int fa,int siz)->void {
        vis[u]=true;
        int sum=(u<=n);
        for(int v:T[u]){
            if(v==fa) continue;
            dfs(dfs,v,u,siz);
            ans+=w[u]*sum*cnt[v];
            sum+=cnt[v];
        }
        ans+=w[u]*sum*(siz-sum);
        cnt[u]=sum;
    };
    for(int i=1;i<=tot;i++){//图可能不连通
        if(vis[i]) continue;
        vector<int>nd;
        queue<int>q;
        q.push(i);
        vis[i]=1;
        int sz=0;
        while(!q.empty()){
            int u=q.front();
            q.pop();
            nd.push_back(u);
            if(u<=n) sz++;
            for(int v:T[u]){
                if(!vis[v]){
                    vis[v]=1;
                    q.push(v);
                }
            }
        }
        for(int u:nd) vis[u]=0;
        dfs(dfs,i,0,sz);
    }
    ans*=2;//两个端点互换
    cout<<ans;
} 

signed main(){
    fastIO;
    int T=1;
    if(Tcase) cin>>T;
	while(T--) ktn();
    return 0;
}