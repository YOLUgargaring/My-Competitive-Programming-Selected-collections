/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: NaN | CLIST: NaN */
/* Problem ID: Luogu P4298 | Problem Link: https://www.luogu.com.cn/problem/P4298  */
/* Time:  2026-07-30 14:49:10 */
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
#define MX INT_MAX/2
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

    pair<vector<int>,vector<int>> queryLR(){
        return {Lmatch,Rmatch};
    }
};

struct Floyd{//Floyd求图中任意两点间的最短路
    int n;//图的节点数
    int INF=MX;//表示两点暂时不可达的无穷大距离
    vector<vector<int>>dis;//dis[u][v]:节点u到节点v的最短距离
    vector<vector<int>>nxt;//nxt[u][v]:当前u到v最短路中,u之后经过的第一个节点

    Floyd(int n):n(n),dis(n+1,vector<int>(n+1,INF)),nxt(n+1,vector<int>(n+1,-1)){
        for(int i=1;i<=n;i++){
            dis[i][i]=INF;
            nxt[i][i]=i;//自己到自己的路径只包含自己
        }
    }

    void addD(int u,int v,int w){//添加一条有向边u->v;若有重边只保留边权最小者
        if(w<dis[u][v]){
            dis[u][v]=w;
            nxt[u][v]=v;//直接边u->v中,u之后经过的第一个节点就是v
        }
    }

    void add(int u,int v,int w){//添加一条无向边u-v
        addD(u,v,w);
        addD(v,u,w);
    }

    void build(){//完成Floyd预处理;调用距离和路径查询接口前必须先调用本函数
        //依次允许节点k作为路径中转点
        //若i->k与k->j均可达,并且经过k更短,就更新i->j的最短路
        for(int k=1;k<=n;k++){
            for(int i=1;i<=n;i++){
                if(dis[i][k]==INF) continue;//i无法到达k,不可能通过k更新其它路径
                for(int j=1;j<=n;j++){
                    if(dis[k][j]==INF) continue;//k无法到达j,两段路径不能拼接
                    if(dis[i][k]+dis[k][j]<dis[i][j]){
                        dis[i][j]=dis[i][k]+dis[k][j];
                        nxt[i][j]=nxt[i][k];
                        //最短路i->j改为i->k->j后,从i出发的第一步应与i->k相同,记录nxt[i][k]
                    }
                }
            }
        }
    }

    int query(int u,int v){//查询u到v的最短距离,需先调用build()
        return dis[u][v];
    }

    bool reachable(int u,int v){//查询u能否到达v,需先调用build()
        return dis[u][v]!=INF;
    }

    vector<int>getPath(int u,int v){//恢复u到v的一条最短路径,需先调用build()
        vector<int>path;
        if(!reachable(u,v)) return path;//不可达时返回空路径
        path.push_back(u);
        while(u!=v){
            u=nxt[u][v];//每次走向当前最短路中的下一节点
            path.push_back(u);
        }
        return path;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m;
    cin>>n>>m;
    //在DAG中选最多相互独立无路径的点数,如路径x->y->z,x与z没有直接边相连,但x可达z,x和z不能同时选
    //DAG为偏序集的哈斯图,即求偏序集中最大反链,由Dilworth定理:最大反链大小=最小链覆盖数
    //对原图邻接矩阵求传递闭包得出对于每个点对(u,v)是否u可达v
    //建立二分图:左边点u,祭祀点u作为链的前面点;右边点v作为链的后面点 -> 若u可达v,连边u->v
    //设原图点数为N,二分图最大匹配数为M,根据Dilworth定理,最多可设置的祭祀点数k=最大反链大小=最小链覆盖数=N-M
    Floyd G(n);
    while(m--){
        int u,v;
        cin>>u>>v;
        G.addD(u,v,1);
    }
    G.build();
    Hungary hun(n,n);
    rep1(i,1,n){
        rep1(j,1,n){
            if(G.reachable(i,j)) hun.addEdge(i,j);
        }
    }
    hun.Macth();
    int ans=n-hun.queryMaxMatch();
    cout<<ans<<endl;
    auto [lm,rm]=hun.queryLR();
    queue<pii>q;//{side,u},side:0为左边点,1为右边点
    vector<bool>visl(n+1);
    vector<bool>visr(n+1);
    rep1(i,1,n){//找到所有未匹配左边点作为起点
        if(!lm[i]){
            visl[i]=true;
            q.push({0,i});
        }
    }
    while(!q.empty()){//BFS跑交错路找出所有独立的点
        auto [d,u]=q.front();
        q.pop();
        if(d==0){
            rep1(v,1,n){
                if(!G.reachable(u,v)||lm[u]==v||visr[v]) continue;
                visr[v]=true;
                q.push({1,v});
            }
        }
        else if(rm[u]&&!visl[rm[u]]){
            visl[rm[u]]=true;
            q.push({0,rm[u]});
        }
    }
    rep1(i,1,n) cout<<((visl[i]&&!visr[i])?1:0);//左边未被匹配一定会被访问,右边该点未被访问,没有其它点可达这个点,即为独立点
    cout<<endl;
    rep1(i,1,n){//每个点是否能强制被选为最佳方案中的一个点
        vector<bool>can(n+1,true);//当点i被强制选了后点u是否还能被选
        can[i]=false;
        rep1(v,1,n){
            if(G.reachable(i,v)||G.reachable(v,i)) can[v]=false;
        }
        Hungary tmp(n,n);
        int V=0;
        rep1(u,1,n){
            if(can[u]){
                V++;
                rep1(v,1,n){
                    if(can[v]&&G.reachable(u,v)) tmp.addEdge(u,v);//对可选的点中按照原图同样的逻辑构建二分图
                }
            }
        }
        tmp.Macth();
        int res=V-tmp.queryMaxMatch();
        res==ans-1?cout<<1:cout<<0;//已经选了点i所以需判断最终最大反链大小是否为原图的-1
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