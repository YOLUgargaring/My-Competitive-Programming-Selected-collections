/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2300 | CLIST: NaN */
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
#define MX INT_MAX
#define MN INT_MIN
#define E 1e-6
#define BIG 1e18
#define mod (int)(998244353)
// #define mod (int)(1e9+7)
#define Tcase 1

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

struct ST{
    const static int M=200001;
	const static int lgN=21;
    int n;
    vector<int>logn;
	vector<vector<int>>mx;//区间最大值
	vector<vector<int>>mn;//区间最小值

    ST(int n): n(n),logn(M),mx(n+1,vector<int>(lgN+1,0)),mn(n+1,vector<int>(lgN+1,0)){}

    void pre(){
        logn[1]=0;
        logn[2]=1;
        for(int i=3;i<M;i++) logn[i]=logn[i/2]+1;
    }//logn预处理

    void init(vector<int>&nums){
        pre();
        for(int i=1;i<=n;i++){
            mx[i][0]=mn[i][0]=nums[i-1];
        }
        for(int j=1;j<=lgN;j++){
            for(int i=1;i+(1<<j)-1<=n;i++){
                mx[i][j]=max(mx[i][j-1],mx[i+(1<<(j-1))][j-1]);
                mn[i][j]=min(mn[i][j-1],mn[i+(1<<(j-1))][j-1]);
            }
        }
    }//造表,1-based	

    int queryMax(int l,int r){//区间max,1-based
        int s=logn[r-l+1];
		int maxlr=max(mx[l][s],mx[r-(1<<s)+1][s]);
        return maxlr;
    }

    int queryMin(int l,int r){//区间min,1-based
        int s=logn[r-l+1];
        int minlr=min(mn[l][s],mn[r-(1<<s)+1][s]);
        return minlr;
    }

    int queryMinMaxDiff(int l,int r){//区间max-min,1-based
        return queryMax(l,r)-queryMin(l,r);
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,q;
    cin>>n>>m>>q;
    KRT krt(n);
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        krt.unio(u,v,i);//维护边的编号
    }
    LCA_BIN lca(krt.tot,krt.tr);
    lca.build(krt);
    //l到r全部连通,即l,l+1,l+2...r-1,r全部连通
    //设need[i]为: 最小的k使得i与i+1在前k条边中连通
    //则need[i]=krt.val[LCA(i,i+1)]
    //对于查询(l,r),答案ans(l,r)=max(i:l->r-1){need[i]}
    vector<int>need(n);//只用前need[i]条边时,编号相邻的i和i+1连通
    for(int i=0;i<n-1;i++) need[i]=krt.val[lca.query(i+1,i+2)];//0-based,需多+1
    ST st(n-1);
    st.init(need);
    while(q--){
        int l,r;
        cin>>l>>r;
        if(l==r) cout<<0<<" ";
        else cout<<st.queryMax(l,r-1)<<" ";
    }
    cout<<endl;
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