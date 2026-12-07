/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2400 | CLIST: NaN */
/* Problem ID: CF 1902 F | Problem Link: https://codeforces.com/contest/1902/problem/F  */
/* Time:  2026-07-25 15:33:38 */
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

struct XOR_Basis{//线性基,用最少的数字表示异或空间
    // const static int H=61;
    const static int H=32;
    vector<int>d;//d[i]:当前线性基中最高位为i的代表元素
    vector<int>pos;//pos[i]:该基向量最晚来自哪个位置,最高位i的方向来自第几个元素
    int cnt;//线性基的秩(人话,插入到线性基中被有效保留的数的个数)

    XOR_Basis():d(H),pos(H),cnt(0){}
    XOR_Basis(int n):d(n),pos(n),cnt(0){}//有参构造,n取所有插入元素的最大值的二进制位数

    bool insert(int x){//将x插入当前线性基
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    return true;
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool insert(int x,int id){//将x插入当前线性基(带位置,用于区间异或查询的插入)
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0){
                    d[i]=x;
                    cnt++;
                    pos[i]=id;
                    return true;
                }
                if(pos[i]<id){
                    swap(pos[i],id);
                    swap(d[i],x);
                }
                x^=d[i];
            }
        }
        return false;
    }

    bool canXorTo(int x){//查询给定数x是否能被当前线性基表示,即x是否可以用当前线性基中的数表示出来
        for(int i=d.size()-1;i>=0;i--){
            if((x>>i)&1){
                if(d[i]==0) return false;
                x^=d[i];
            }
        }
        return true;;
    }

    void rebuild(){//重构线性基以便K-th异或查询
        for(int i=0;i<d.size();i++){
            for(int j=i-1;j>=0;j--){
                if((d[i]>>j)&1)
                    d[i]^=d[j];
            }
        }
        int id=0;
        for(int i=0;i<d.size();i++){
            if(d[i]){
                swap(d[id],d[i]);
                id++;
            }
        }
    }

    int queryMax(){//查询当前线性基所能异或出的最大值
        int res=0;
        for(int i=d.size()-1;i>=0;i--) res=max(res,res^d[i]);
        return res;
    }

    int queryMax(int L){//查询当前线性基对于原数组排除位置L之前的数所能异或出的最大值(通常用于区间异或查询)
        int res=0;
        for(int i=d.size()-1;i>=0;i--){
            if(pos[i]>=L) res=max(res,res^d[i]);
        }
        return res;
    }

    int queryCount(int x,int n){//查询当前长度为n的数组/前缀的子序列XORSUM=x的子序列个数
        if(canXorTo(x)) return 1LL<<(n-cnt);//方案数为2^(n-cnt),根据题目要求可在此处改为带模快速幂
        return 0;
    }

    int queryKth(int k,int n){//查询当前线性基能异或出的第k小的值,n:原数组大小
        bool canZero=(cnt<n);//秩小于数组大小,说明原数组存在线性相关的数,XOR第一小为0
        int all=(1LL<<cnt)-(canZero?0:1);//子序列可以异或出的结果总数
        if(k>all) return -1;
        if(canZero) k--;
        int res=0;
        for(int i=0;i<cnt;i++){
            if((k>>i)&1) res^=d[i];
        }
        return res;
    }

    void copy(vector<int>&a){//线性基复制,将另一个线性基的d[]复制进一个空线性基
        for(int &x:a) insert(x);
    }
};

struct LCA_RMQ{//欧拉序RMQ法LCA
    constexpr static int J=21;//logN
    int n;
    vector<vector<int>>tr;
    vector<int>dfn;//欧拉序
    int tot;
    vector<int>dep;
    vector<int>pos;//每个节点首次出现的位置
    vector<array<int,J>>ST;
    vector<int>logn;

    LCA_RMQ(int n):n(n),tr(n+1),dfn(2*n),tot(0),dep(2*n),pos(n+1),ST(2*n),logn(2*n+1){}
    
    void add(int u,int v){//建树
        tr[u].push_back(v);
        tr[v].push_back(u);
    }
    
    int mindep(int p1,int p2){//比较两位置深度,返回较浅者的位置
        return dep[p1]<dep[p2]?p1:p2;
    }
    
    void dfs(int u,int fa,int d){
        pos[u]=tot;
        dfn[tot]=u;
        dep[tot]=d;
        tot++;
        for(int v:tr[u]){
            if(v==fa) continue;
            dfs(v,u,d+1);
            dfn[tot]=u;
            dep[tot]=d;
            tot++;
        }
    }
    
    void STbuild(){//构建稀疏表
        logn[1]=0;
        logn[2]=1;
        for(int i=3;i<=tot;i++) logn[i]=logn[i/2]+1;
        for(int i=0;i<=tot;i++) ST[i][0]=i;
        for(int j=1;(1<<j)<=tot;j++){
            for(int i=0;i+(1<<j)-1<tot;i++){
                ST[i][j]=mindep(ST[i][j-1],ST[i+(1<<(j-1))][j-1]);
            }
        }
    }
    
    int rmq(int l,int r){//RMQ查询区间深度最小值的位置
        int k=logn[r-l+1];
        return mindep(ST[l][k],ST[r-(1<<k)+1][k]);
    }
    
    void build(int s){//以s为根节点预处理
        dfs(s,0,1);
        STbuild();
    }
    
    int query(int u,int v){//欧拉序RMQ法求u,v的LCA
        int l=pos[u];
        int r=pos[v];
        if(l>r) swap(l,r);
        int p=rmq(l,r);
        return dfn[p];
    }
};

/*
    对于一棵n个节点,点权为a[1],a[2]...a[n]的树,查询树上路径x<->y的节点子集的点权异或是否能等于k
    由于a[i],k<=2^20,点权形成的异或空间的秩最多为20 -> 一条树上路径不需要保留所有点权,保留最多20个关键点即可
    子集能否异或出k -> 插入线性基后,直接调用`canXorTo(k)`即可查询 -> 关键在于将路径上的节点(关键点)插入线性基
    设pathup[u][]:u->root这条路径上所有点权线性无关的点
    即对于每个u,路径u->fa[u]->fa[fa[u]]->...->root中点权插入线性基后使线性基秩增加的点
    构建pathup[][]: 先得到每个节点的父节点数组fa[],以及树的父节点先于子节点访问的层次遍历序order[]
    得到fa[]和order[]后,按照order[]的顺序依次构建pathup[u][] -> 线性基先插入a[u],再按原有顺序插入pathup[fa[u]]的点权来构建
    将路径x<->y的关键点点权插入线性基:设LCA{x,y}=z,则x<->y这条路径可拆为x<->z<->y
    处理x<->z:pathup[x][]中的节点均为x及其祖先节点,若其中的某个节点v是y的祖先,则该节点v就是z或z的祖先,需排除该节点v
    反之,pathup[x][]中不被排除的关键点保留,其点权插入线性基 -> 随后同理处理y<->z
    z可能在这两段处理中被排除,所以处理后需单独插入z的点权 -> 至此x<->y路径上所有关键点的点权被插入至线性基,直接调用接口查询即可
*/

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n;
    cin>>n;
    vector<int>a(n+1);
    rep1(i,1,n) cin>>a[i];
    LCA_RMQ lca(n);
    rep0(i,1,n){
        int u,v;
        cin>>u>>v;
        lca.add(u,v);
    }
    lca.build(1);//建立O(1)查询LCA
    vector<int>fa(n+1);//各节点父节点
    vector<int>order;//树的层序遍历序:父节点先于子节点
    vector<vector<int>>pathup(n+1);//pathup[u][]:从u往根节点走时,点权使线性基的秩增加的节点
    order.push_back(1);
    rep0(i,0,order.size()){//层序遍历树:得到每个节点的父节点以及父节点先于子节点访问的层次遍历序
        int u=order[i];
        range(v,lca.tr[u]){
            if(v==fa[u]) continue;
            fa[v]=u;
            order.push_back(v);
        }
    }
    range(u,order){//构造pathup[u][],从u本身开始,其父节点在后
        XOR_Basis xbs;
        if(xbs.insert(a[u])) pathup[u].push_back(u);
        range(v,pathup[fa[u]]){
            if(xbs.insert(a[v])) pathup[u].push_back(v);
        }
    }
    auto query=[&](int x,int y,int k)->string {//查询
        XOR_Basis xbs;
        int z=lca.query(x,y);
        range(v,pathup[x]){//插入x<->z的关键点点权
            if(lca.query(v,y)!=v) xbs.insert(a[v]);
        }
        range(v,pathup[y]){//插入y<->z的关键点点权
            if(lca.query(v,x)!=v) xbs.insert(a[v]);
        }
        xbs.insert(a[z]);//单独插入z的点权
        if(xbs.canXorTo(k)) return "YES";//调用接口直接查询
        return "NO";
    };
    int q;
    cin>>q;
    while(q--){
        int x,y,k;
        cin>>x>>y>>k;
        cout<<query(x,y,k)<<endl;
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