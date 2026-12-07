/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2500 | CLIST: 2692 */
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
#define MX LLONG_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 0

using namespace std;

struct KRT{//Kruskal重构树,每次合并时创建一个新节点最为两个连通块根的父节点,此模板常与【LCA倍增法/树上倍增】 搭配使用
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

    void unio(int x,int y,int w){//连通块合并,重构树构建
        int fx=find(x);
        int fy=find(y);
        if(fx==fy) return;
        tot++;
        val[tot]=w;
        fa[tot]=tot;
        fa[fx]=fa[fy]=tot;
        tr[tot].push_back(fx);
        tr[tot].push_back(fy);
    }

    bool chk(int x,int y){//判断x和y是否不属于同一个连通块
        return find(x)^find(y);
    }
};

struct LCA_BIN{//倍增法求LCA,因为KRT可能为森林,和普通模板构建LCA树的方式不同
    constexpr static int J=20;
    int n;
    vector<vector<int>>&tr;
    vector<array<int,J>>fa;//节点i的第2^j个祖先
    vector<int>dep;//节点i的深度

    LCA_BIN(int n,vector<vector<int>>&tree):n(n),tr(tree),fa(n+1),dep(n+1,0){
        for(auto&row:fa) row.fill(0);
    }

    void dfs(int rt){
        for(auto v:tr[rt]){
            fa[v][0]=rt;//第一个祖先就是父节点
            dep[v]=dep[rt]+1;//深度等于父节点深度加1
            for(int i=1;i<J;i++){
                //第2^j个祖先等于第2^(j-1)个祖先的第2^(j-1)个祖先
                fa[v][i]=fa[fa[v][i-1]][i-1];
            }
            dfs(v);
        }
    }

    void build(KRT &krt){//原图不连通时KRT重构结果为森林,需要修改LCA构建逻辑
        for(int i=1;i<=n;i++){
            if(krt.fa[i]==i) dfs(i);
        }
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
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,k,q;
    cin>>n>>m>>k>>q;
    vector<array<int,3>>eg(m);
    vector<vector<pii>>tu(n+1);
    for(auto &e:eg){
        cin>>e[0]>>e[1]>>e[2];
        tu[e[0]].push_back({e[1],e[2]});
        tu[e[1]].push_back({e[0],e[2]});
    }
    //需要充电桩u<->v的路径长度len<=c,每到达一次充电桩电池电量回满,电池容量c即为每段不充电路径长度的最大值
    //此最大值需要最小化 -> 路径边权最大值最小化 -> Kruskal重构树/MST+LCA -> P2245
    //构造一张只含有充电桩的图 -> 压缩边权为往返两个充电桩之间不充电所需的最小电量
    //问题转化为,对于查询(u,v),求路径u<->v的边权最大值的最小值 -> 同P2245
    vector<int>dis(n+1,MX/2);//每个点距离其最近的充电桩的最短距离
    vector<int>chg(n+1);//每个点距离其最近的充电桩编号
    prque<pii,vector<pii>,greater<pii>>pq;
    for(int i=1;i<=k;i++){
        dis[i]=0;
        chg[i]=i;
        pq.push({0,i});
    }
    while(!pq.empty()){//多源点Dijkstra求每个点距离其最近充电桩的距离与编号
        auto [d,u]=pq.top();
        pq.pop();
        if(d!=dis[u]) continue;
        for(auto &[v,w]:tu[u]){
            if(d+w<dis[v]){
                dis[v]=d+w;
                chg[v]=chg[u];
                pq.push({dis[v],v});
            }
        }
    }
    //对于原图边u<-'w'->v,若chg[u]!=chg[v],说明此边跨越了两个充电桩区域,可压缩为chg[u]<-'dis[u]+w+dis[v]'->chg[v]
    //对于电池电量C,若压缩图中存在一条边权不超过C的边,就有一条原图中的路径长度不超过C
    //原图中电量C的电池能让u,v两个充电桩互相可达<=>压缩图中只保留边权<=C的边后,u,v连通 -> 边权阈值连通性模型
    vector<array<int,3>>ntu;
    for(auto[u,v,w]:eg){
        if(chg[u]==chg[v]) continue;
        ntu.push_back({chg[u],chg[v],dis[u]+w+dis[v]});
    }
    sort(all(ntu),[](const array<int,3>&a,const array<int,3>&b){return a[2]<b[2];});
    KRT krt(k);//注: 此时重构树的叶子是充电桩1到k
    for(auto[u,v,w]:ntu) krt.unio(u,v,w);
    LCA_BIN lca(krt.tot,krt.tr);
    lca.build(krt);
    while(q--){
        int u,v;
        cin>>u>>v;
        int ans=krt.val[lca.query(u,v)];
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