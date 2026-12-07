/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
/* Problem ID: CF 1051 F | Problem Link: https://codeforces.com/problemset/problem/1051/F  */
/* Time:  2026-07-22 21:58:09 */
// #pragma GCC optimize("O3,unroll-loops")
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
#define MN LLONG_MIN/2
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

class Kruskal{
public:
    struct Edge{
        int u,v,w;
    };

private:
    //并查集查询并进行路径压缩
    static int find(int x,vector<int>&parent){
        if(parent[x]==x) return x;
        return parent[x]=find(parent[x],parent);
    }

    //按连通块大小合并;原本不连通时返回true,已经连通时返回false
    static bool unite(int x,int y,vector<int>&parent,vector<int>&size){
        int rx=find(x,parent);
        int ry=find(y,parent);
        if(rx==ry) return false;
        if(size[rx]<size[ry]) swap(rx,ry);
        parent[ry]=rx;
        size[rx]+=size[ry];
        return true;
    }

public:
    //对外接口:使用Kruskal算法求无向图的最小或最大生成树
    //minimum=true时求最小生成树,minimum=false时求最大生成树
    //返回值first表示图是否连通,second表示生成树边权和
    //最小生成树调用:Kruskal::build(n,edge)
    //最大生成树调用:Kruskal::build(n,edge,false)
    static pair<bool,int> build(int n,vector<Edge>edge,bool minimum=true){
        if(n==0) return {false,0};
        //参数edge按值传入,因此内部排序不会改变调用者保存的原边集
        //[minimum]表示让排序函数读取minimum,从而切换边权升序或降序
        sort(edge.begin(),edge.end(),[minimum](const Edge&a,const Edge&b){
            if(minimum) return a.w<b.w;
            return a.w>b.w;
        });
        vector<int>parent(n+1);
        vector<int>size(n+1,1);
        for(int i=1;i<=n;i++) parent[i]=i;
        int sum=0;
        int cnt=0;
        for(int i=0;i<(int)edge.size();i++){
            if(!unite(edge[i].u,edge[i].v,parent,size)) continue;
            sum+=edge[i].w;
            cnt++;
            if(cnt==n-1) break;
        }
        return {cnt==n-1,sum};
    }

    //把全部边拆成"生成树边"和"多余边"两组,不按照边权排序,任意一棵生成树
    static pair<vector<Edge>,vector<Edge>> split(int n,vector<Edge>&edge){
        vector<int>parent(n+1);
        vector<int>size(n+1,1);
        for(int i=1;i<=n;i++) parent[i]=i;
        vector<Edge>treeEdge,extraEdge;
        for(auto &e:edge){
            if(unite(e.u,e.v,parent,size)) treeEdge.push_back(e);
            else extraEdge.push_back(e);
        }
        return {treeEdge,extraEdge};
    }
};

struct LCA_BIN{//倍增法求LCA及其功能扩展,本质运用树上倍增
    constexpr static int J=20;
    int n,s;
    vector<vector<pii>>tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<int>dep;//节点i的深度
    vector<int>dis;//节点i到根节点的路径长度

    LCA_BIN(int n):n(n),tr(n+1),fa(n+1),dep(n+1,0),dis(n+1,0){
        for(auto&row:fa) row.fill(0);
    }

    void add(int u,int v,int w){//建树
        tr[u].push_back({v,w});
        tr[v].push_back({u,w});
    }

    void dfs(int rt,int fnd,int fw){//rt为当前节点,fnd为父节点,fw为父节点到当前节点的边权
        fa[rt][0]=fnd;//第一个祖先就是父节点
        dep[rt]=dep[fnd]+1;//深度等于父节点深度加1
        dis[rt]=dis[fnd]+fw;
        for(int i=1;i<J;i++){
            //第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
            fa[rt][i]=fa[fa[rt][i-1]][i-1];
        }
        for(auto[v,w]:tr[rt]){
            if(v==fnd) continue;
            dfs(v,rt,w);
        }
    }

    void build(int s){//以s为根节点预处理
        this->s=s;
        dfs(s,0,0);
    }

    int query(int u,int v){//倍增法求u,v的LCA
        if(dep[u]<dep[v]) swap(u,v);//选取较深的节点
        int dif=dep[u]-dep[v];
        for(int i=0;i<J;i++){
            if(dif&(1<<i)){
                u=fa[u][i];
            }
        }
        if(u==v) return u;//若此时u=v,则u,v均为它们自己的祖先
        for(int i=J-1;i>=0;i--){
            if(fa[u][i]!=fa[v][i]){
                u=fa[u][i];
                v=fa[v][i];
            }
        }
        return fa[u][0];
    }

    int queryTreeDis(int u,int v){//返回树上u到v的路径长度
        int l=query(u,v);
        return dis[u]+dis[v]-2*dis[l];
    }
};

struct Dijkstra{//Dijkstra求非负权有向图的单源最短路
    int n;//图的节点数
    int INF;//表示不可达的无穷大距离
    vector<vector<pii>>tu;//tu[u]存储{终点v,边权w}
    vector<int>dis;//dis[u]:起点s到节点u的最短距离
    vector<int>pre;//pre[u]:最短路中节点u的前一个节点,用于恢复路径

    Dijkstra(int n):n(n),INF(LLONG_MAX/4),tu(n+1),dis(n+1),pre(n+1){}

    void add(int u,int v,int w){//向图中添加一条非负权有向边u->v
        tu[u].push_back({v,w});
    }

    void build(int s){//以s为起点求到所有节点的最短路;调用查询接口前必须先调用本函数
        fill(dis.begin(),dis.end(),INF);//fill将dis容器中的所有元素统一赋值为INF
        fill(pre.begin(),pre.end(),-1);
        dis[s]=0;
        //priority_queue默认是大根堆;greater<pii>使其变为小根堆,pii按first优先比较,所以存储{距离,节点}
        priority_queue<pii,vector<pii>,greater<pii>>pq;
        pq.push({0,s});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dis[u]) continue;//同一节点可能多次进入堆;若d不是当前最短距离,说明这是过期状态,直接跳过
            for(auto &[v,w]:tu[u]){
                if(dis[u]+w<dis[v]){//经过u可以得到更短的s->v路径
                    dis[v]=dis[u]+w;
                    pre[v]=u;
                    pq.push({dis[v],v});
                }
            }
        }
    }

    int query(int u){//查询起点到节点u的最短距离,需先调用build(s)
        return dis[u];
    }

    bool reachable(int u){//查询节点u是否能从起点到达,需先调用build(s)
        return dis[u]!=INF;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    vector<Kruskal::Edge>eg(m);
    for(auto &e:eg) cin>>e.u>>e.v>>e.w;
    //有m-n<=20得,此图为稀疏图且几乎为一棵树
    //生成原图的任意生成树,原图边分为生成树的边和非生成树的边,简称树边/非树边
    //对于u<->v的最短路,分为两种情况:
    //1.最短路完全走树边: 直接求u,v的树上路径
    //2.最短路至少走了一条非树边: 最短路上必定存在非树边的某个中转点k,dis(u,v)=dis(u,k)+dis(k,v)
    //非树边最多21条,中转点最多42个,跑42次Dijkstra -> 时间复杂度OK
    auto [treeE,exE]=Kruskal::split(n,eg);//分边
    LCA_BIN lca(n);
    for(auto &e:treeE) lca.add(e.u,e.v,e.w);//拿树边构建LCA
    lca.build(1);
    vector<int>knd;//非树边的中转点
    for(auto &e:exE){
        knd.push_back(e.u);
        knd.push_back(e.v);
    }
    sort(all(knd));
    knd.erase(unique(all(knd)),knd.end());//去重
    Dijkstra G(n);
    for(auto &e:eg){
        G.add(e.u,e.v,e.w);
        G.add(e.v,e.u,e.w);
    }
    vector<vector<int>>kdis;//以k个中转点为源点的k源最短路路径长度数组
    for(int k:knd){
        G.build(k);
        kdis.emplace_back(G.dis);
    }
    int q;
    cin>>q;
    while(q--){
        int u,v;
        cin>>u>>v;
        int ans=lca.queryTreeDis(u,v);
        for(auto &d:kdis) ans=min(ans,d[u]+d[v]);
        cout<<ans<<endl;
    }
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