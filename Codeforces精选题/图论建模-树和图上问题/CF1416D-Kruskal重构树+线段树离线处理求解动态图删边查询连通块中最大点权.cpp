/*Coding by YOLU_gargaring*/
/* Codeforces and other OI competition version | Statu of this problem: NaN */
/* Rating of this problem: 2600 | CLIST: NaN */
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
#define vecout(name) for(auto&x:name) cout<<x<<" ";cout<<endl;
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
#define Tcase 0

using namespace std;

struct KRT{//Kruskal重构树
    vector<int>fa;
    vector<vector<int>>tr;
    int tot;
    KRT(int n):fa(2*n+5),tr(2*n+5),tot(n){
        for(int i=1;i<=n;i++) fa[i]=i;
    }
    int find(int x){
        if(fa[x]==x) return x;
        else return fa[x]=find(fa[x]);
    }
    void unio(int x,int y){
        int fx=find(x);
        int fy=find(y);
        if(fx==fy) return;
        tot++;
        fa[tot]=tot;
        fa[fx]=fa[fy]=tot;
        tr[tot].push_back(fx);
        tr[tot].push_back(fy);
    }
};

struct SegTree{//单点更新和区间最大值查询线段树
    int n;
    vector<pii>tr;//tr[i]:{当前区间最大值,该最大值在欧拉序中的位置}
    SegTree(int siz):n(siz),tr(2*siz,{0,0}){}
    void build(vector<pii>& a){
        for(int i=1;i<=n;i++) tr[n+i-1]=a[i];
        for(int i=n-1;i;i--) tr[i]=max(tr[i<<1],tr[i<<1|1]);
    }
    void update(int p,pii x){
        p=n+p-1;
        tr[p]=x;
        for(p>>=1;p>0;p>>=1) tr[p]=max(tr[p<<1],tr[p<<1|1]);
    }
    pii query(int l,int r){
        pii ans={0,0};
        l=n+l-1;
        r=n+r-1;
        while(l<=r){
            if(l&1) ans=max(ans,tr[l++]);
            if(!(r&1)) ans=max(ans,tr[r--]);
            l>>=1;
            r>>=1;
        }
        return ans;
    }
};

/*=============...solving...=============*/
void solve_by_YOLU(){
    int n,m,q;
    cin>>n>>m>>q;
    vector<int>p(n+1);
    vector<pii>eg(m+1);
    vector<pii>qs(q+1);
    vector<int>del(m+1);
    //删边难维护,考虑倒序将删边改为加边
    //读完所有操作标记会被删除的边,建立所有删边操作完成后的图
    //倒序扫描,遇到删边操作,将第i条边加回,在KRT中合并;遇到查询操作,并查集中v的根即正序执行到这条查询时的连通块,保存此根
    //建立KRT后,dfs得到每个节点子树中原图节点的欧拉时序区间[in,out]
    //连通块中点权最大值 -> 重构树中子树最大值 -> 线段树区间最大值
    //线段树维护每个原图点权,对查询保存的根rt,查询[in[rt],out[rt]]的最大值,然后将该最大值所在叶节点单点更新为0
    for(int i=1;i<=n;i++) cin>>p[i];
    for(int i=1;i<=m;i++) cin>>eg[i].first>>eg[i].second;
    for(int i=1;i<=q;i++){
        cin>>qs[i].first>>qs[i].second;
        if(qs[i].first==2) del[qs[i].second]=1;
    }
    KRT krt(n);
    for(int i=1;i<=m;i++){
        if(!del[i]) krt.unio(eg[i].first,eg[i].second);
    }
    for(int i=q;i>=1;i--){//倒序加回边,遇到查询时,当前并查集恰好是该时刻的连通块划分
        if(qs[i].first==2){
            int id=qs[i].second;
            krt.unio(eg[id].first,eg[id].second);
        }
        else qs[i].second=krt.find(qs[i].second);
    }
    vector<int>in(krt.tot+1);
    vector<int>out(krt.tot+1);
    int tim=1;
    for(int i=1;i<=krt.tot;i++){//迭代DFS
        if(krt.fa[i]!=i) continue;
        vector<pii>stk={{i,0}};//显式栈避免递归爆栈
        while(!stk.empty()){
            auto[u,vis]=stk.back();
            stk.pop_back();
            if(!vis){
                if(u<=n){
                    in[u]=out[u]=tim++;
                    continue;
                }
                stk.push_back({u,1});
                stk.push_back({krt.tr[u][1],0});
                stk.push_back({krt.tr[u][0],0});
            }
            else{
                in[u]=in[krt.tr[u][0]];
                out[u]=out[krt.tr[u][1]];
            }
        }
    }
    vector<pii>a(n+1,{0,0});
    for(int i=1;i<=n;i++) a[in[i]]={p[i],in[i]};
    SegTree seg(n);
    seg.build(a);
    for(int i=1;i<=q;i++){
        if(qs[i].first==2) continue;
        int rt=qs[i].second;
        auto [ans,pos]=seg.query(in[rt],out[rt]);
        cout<<ans<<endl;
        if(ans>0) seg.update(pos,{0,pos});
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